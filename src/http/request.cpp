#include "request.h"
#include <ranges>
#include <regex>
#include "exception.h"
#include "socket-reader.h"

using namespace musings::http;

namespace {
    bool equal_ignoring_case(std::string_view a, std::string_view b) {
        auto cmp = [](unsigned char au, unsigned char bu) {
            return std::tolower(au) == std::tolower(bu);
        };
        return std::ranges::equal(a, b, cmp);
    }

    template<typename LengthExceptionT>
    asio::awaitable<std::string> read_line(SocketReader& socket) {
        try {
            co_return co_await socket.read_line();
        } catch (std::length_error) {
            throw LengthExceptionT();
        }
    }

    auto split_header_values(std::string_view view) {
        // Split values per RFC 9110 §5.2-3.
        return view
            | std::views::split(',')
            | std::views::transform([](auto&& subrange) {
                std::string_view value(subrange.begin(), subrange.end());

                auto start = value.find_first_not_of(" \t");
                if (start == std::string_view::npos)
                    start = value.length();
                value.remove_prefix(start);

                return value;
            });
    }
}

asio::awaitable<std::optional<Request>> Request::read(SocketReader& socket) {
    Request request;
    co_await request.read_start_line(socket);

    // We get an EOF here if the user agent closes the connection gracefully.
    // We do not check again after this because future EOFs are an exception.
    if (!socket)
        co_return std::nullopt;

    co_await request.read_headers(socket);
    co_await request.read_body(socket);
    co_return request;
}

bool Request::persistent() const {
    auto connection = header(RequestHeader::Connection);
    if (equal_ignoring_case(connection, "keep-alive"))
        return true;
    if (equal_ignoring_case(connection, "close"))
        return false;

    return protocol_ == Protocol::HTTP_1_1;
}

void Request::header(RequestHeader key, std::string_view value) {
    auto [it, inserted] = headers_.try_emplace(key, value);
    if (!inserted)
        it->second.append(std::string(", ") += value);
}

asio::awaitable<void> Request::read_start_line(SocketReader& socket) {
    std::string line;
    do
        line = co_await read_line<RequestTooLong>(socket);
    while (socket && line.empty());

    // We get an EOF here if the user agent closes the connection gracefully.
    if (!socket)
        co_return;

    std::regex pattern(R"((\w+) ([^ \r\n]+) ?([^ \r\n]*))");
    std::smatch matches;
    if (!std::regex_match(line, matches, pattern))
        throw BadRequest("start line format is invalid");

    std::string method = matches[1].str();
    if (equal_ignoring_case(method, "GET"))
        method_ = Method::GET;
    else if (equal_ignoring_case(method, "HEAD"))
        method_ = Method::HEAD;
    else
        throw MethodNotSupported();

    target_ = matches[2].str();
    if (target_.length() > max_target_size)
        throw TargetTooLong();

    std::string protocol;
    if (matches[3].matched)
        protocol = matches[3].str();
    if (equal_ignoring_case(protocol, "http/1.0"))
        protocol_ = Protocol::HTTP_1_0;
    else if (equal_ignoring_case(protocol, "http/1.1"))
        protocol_ = Protocol::HTTP_1_1;
    else
        throw UnsupportedProtocol();
}

asio::awaitable<void> Request::read_headers(SocketReader& socket) {
    int header_count = 0;
    for (; header_count <= max_header_count; header_count++) {
        std::string line = co_await read_line<HeaderTooLong>(socket);
        if (line.empty())
            break;

        std::regex pattern(R"(([\w-]+):\s*([^\r\n]+?)\s*)");
        std::smatch matches;
        if (!std::regex_match(line, matches, pattern))
            throw BadRequest("header format is invalid");

        auto name = matches[1].str();
        auto value = matches[2].str();

        if (equal_ignoring_case(name, "accept"))
            header(RequestHeader::Accept, value);
        else if (equal_ignoring_case(name, "accept-language"))
            header(RequestHeader::AcceptLanguage, value);
        else if (equal_ignoring_case(name, "connection"))
            header(RequestHeader::Connection, value);
        else if (equal_ignoring_case(name, "content-length"))
            header(RequestHeader::ContentLength, value);
        else if (equal_ignoring_case(name, "transfer-encoding"))
            header(RequestHeader::TransferEncoding, value);
    }

    if (header_count > max_header_count)
        throw HeadersTooNumerous();
}

asio::awaitable<void> Request::read_body(SocketReader& socket) {
    auto content_length = header(RequestHeader::ContentLength);
    auto transfer_encoding = header(RequestHeader::TransferEncoding);

    // (RFC 9112 §6.3 #3) If both are set, it "ought" to be an error.
    if (!content_length.empty() && !transfer_encoding.empty())
        throw BadRequest("content-length and transfer-encoding are both set");

    if (!content_length.empty()) {
        // RFC 9110 §8.6 says we MAY reject a comma-separated list,
        // but RFC 9112 §6.3 #5 implies that it should be accepted.
        // Both sources require all values to be the same.
        auto values = split_header_values(content_length);
        auto value = *values.begin();
        for (auto iter = values.begin(); iter != values.end(); ++iter) {
            if (*iter != value)
                throw BadRequest("content-length values differ");
        }

        bool is_valid = std::ranges::all_of(value, [](unsigned char c) {
            return std::isdigit(c);
        });
        if (!is_valid)
            throw BadRequest("content-length is invalid");

        if (value != "0")
            throw ContentTooLong();
    }

    if (!transfer_encoding.empty()) {
        std::string line = co_await read_line<RequestTooLong>(socket);
        std::string_view last_encoding = "";
        for (auto encoding : split_header_values(transfer_encoding))
            last_encoding = encoding;

        // (RFC 9112 §6.3 #4) If the last isn't "chunked", it's a bad request.
        if (!equal_ignoring_case(last_encoding, "chunked"))
            throw BadRequest("transfer-encoding must end with chunked");

        // (RFC 9112 §7.1) The chunk begins with its size.
        int length = 0;
        auto end = line.data() + line.length();
        if (std::from_chars(line.data(), end, length).ec != std::errc{})
            throw BadRequest("chunked body format is invalid");

        // I will assume that the rest of the chunk is formatted correctly.

        if (length > 0)
            throw ContentTooLong();

        // (RFC 9112 §7.1) The last chunk has no data. No more to read.
    }
}
