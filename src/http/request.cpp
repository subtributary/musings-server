#include "request.h"
#include <ranges>
#include <regex>
#include "exceptions.h"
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
    switch (protocol) {
        case Protocol::HTTP_1_0:
            return headers.connection == headers::ConnectionHeader::KeepAlive;
        case Protocol::HTTP_1_1:
            return headers.connection != headers::ConnectionHeader::Close;
        default:
            throw std::logic_error("unexpected enum value");
    }
}

void Request::parse_method(std::string_view raw) {
    if (equal_ignoring_case(raw, "GET"))
        method = RequestMethod::Get;
    else if (equal_ignoring_case(raw, "HEAD"))
        method = RequestMethod::Head;
    else if (equal_ignoring_case(raw, "OPTIONS"))
        method = RequestMethod::Options;
    else
        throw MethodNotSupported();
}

void Request::parse_protocol(std::string_view raw) {
    if (equal_ignoring_case(raw, "http/1.0"))
        protocol = Protocol::HTTP_1_0;
    else if (equal_ignoring_case(raw, "http/1.1"))
        protocol = Protocol::HTTP_1_1;
    else
        throw UnsupportedProtocol();
}

void Request::parse_target(std::string_view raw) {
    if (raw.length() > max_target_size)
        throw TargetTooLong();

    auto parsed = Uri::parse(raw);
    if (!parsed.has_value())
        throw BadRequest("target format is invalid");
    if (parsed->path().empty())
        throw BadRequest("target path is empty");
    if (parsed->raw() == "*" && method != RequestMethod::Options)
        throw BadRequest("target is a wildcard");
    if (parsed->raw() != "*" && !parsed->path().starts_with('/'))
        throw BadRequest("target lacks a slash prefix");

    target = *std::move(parsed);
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

    parse_method(matches[1].str());
    parse_target(matches[2].str());
    parse_protocol(matches[3].str());
}

asio::awaitable<void> Request::read_headers(SocketReader& socket) {
    std::regex pattern(R"(([\w-]+):\s*([^\r\n]+?)\s*)");

    int header_count = 0;
    for (; header_count <= max_header_count; header_count++) {
        std::string line = co_await read_line<HeaderTooLong>(socket);
        if (line.empty())
            break;

        std::smatch matches;
        if (!std::regex_match(line, matches, pattern))
            throw BadRequest("header format is invalid");

        auto name = matches[1].str();
        auto value = matches[2].str();

        if (equal_ignoring_case(name, "accept-language"))
            headers.accept_language.parse(value);
        else if (equal_ignoring_case(name, "connection"))
            headers.connection.parse(value);
        else if (equal_ignoring_case(name, "content-length"))
            headers.content_length.parse(value);
        else if (equal_ignoring_case(name, "transfer-encoding"))
            headers.transfer_encoding.parse(value);
    }

    if (header_count > max_header_count)
        throw HeadersTooNumerous();

    if (!headers.accept_language.valid())
        throw BadRequest("accept-language header is invalid");
    if (!headers.connection.valid())
        throw BadRequest("connection header is invalid");
    if (!headers.content_length.valid())
        throw BadRequest("content-length header is invalid");
    if (!headers.transfer_encoding.valid())
        throw BadRequest("transfer-encoding header is invalid");
}

asio::awaitable<void> Request::read_body(SocketReader& socket) {
    // (RFC 9112 §6.3 #3) If both are set, it "ought" to be an error.
    if (!headers.content_length.empty() && !headers.transfer_encoding.empty())
        throw BadRequest("content-length and transfer-encoding are both set");

    // We only accept zero-length content.
    // We have to evaluate the body to check this.

    if (!headers.content_length.empty() && headers.content_length.value() > 0)
        throw ContentTooLong();

    if (headers.transfer_encoding.chunked()) {
        // (RFC 9112 §7.1) The chunk begins with its size.
        int length = 0;
        std::string line = co_await read_line<RequestTooLong>(socket);
        auto end = line.data() + line.length();
        if (std::from_chars(line.data(), end, length).ec != std::errc{})
            throw BadRequest("chunked body format is invalid");

        // I will assume that the rest of the chunk is formatted correctly.

        if (length > 0)
            throw ContentTooLong();

        // (RFC 9112 §7.1) The last chunk has no data. No more to read.
    }
}
