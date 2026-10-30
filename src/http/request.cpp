#include "request.h"

#include <ranges>
#include <regex>

#include "exception.h"

using namespace musings::http;
using tcp = asio::ip::tcp;

namespace {
    std::string lowercase(std::string value) {
        std::ranges::transform(value, value.begin(), [](unsigned char c) {
            return std::tolower(c);
        });
        return value;
    }

    auto split_lines(std::string_view view) {
        return view
            | std::views::split('\n')
            | std::views::transform([](auto&& subrange) {
                std::string_view line{subrange.data(), subrange.size()};
                if (!line.empty() && line.back() == '\r')
                    line.remove_suffix(1);
                return line;
            });
    }

    std::string trim_end(std::string s) {
        auto not_space = [](unsigned char c) { return !std::isspace(c); };
        auto it = std::ranges::find_if(s | std::views::reverse, not_space);
        s.erase(it.base(), s.end());
        return s;
    }
}

asio::awaitable<Request> Request::read(tcp::socket& socket, asio::streambuf& buffer)
{
    assert(buffer.capacity() == max_message_size);

    try {
        constexpr auto delim = "\r\n\r\n";
        co_await asio::async_read_until(socket, buffer, delim, asio::use_awaitable);
    } catch (std::length_error) {
        throw RequestTooLong();
    }

    std::istream in(&buffer);
    co_return read(in);
}

Request Request::read(std::istream& in) {
    Request request;
    request.read(std::string{
        std::istreambuf_iterator(in),
        std::istreambuf_iterator<char>()
    });
    return request;
}

void Request::read(std::string_view message) {
    auto lines = split_lines(message);
    if (lines.empty())
        throw BadRequest("message is empty");
    auto line_iter = lines.begin();

    parse_start_line(*line_iter++);

    while (line_iter != lines.end() && !(*line_iter).empty()) {
        parse_header_line(*line_iter++);
    }

    if (line_iter == lines.end())
        throw BadRequest("last header lacks a newline");
    if (++line_iter == lines.end())
        throw BadRequest("headers lack a terminating empty line");
    ++line_iter;

    // We don't support anything that needs a body.
    if (line_iter != lines.end() || content_length() > 0)
        throw BodyTooLong();
}

void Request::parse_start_line(std::string_view line) {
    std::regex pattern(R"((\w+) ([^ \r\n]+) ?([^ \r\n]*))");
    std::match_results<std::string_view::const_iterator> matches;
    if (!std::regex_match(line.begin(), line.end(), matches, pattern))
        throw BadRequest("start line format is invalid");

    std::string method = lowercase(matches[1].str());
    if (method == "get")
        method_ = Method::GET;
    else if (method == "head")
        method_ = Method::HEAD;
    else
        throw MethodNotSupported();

    target_ = matches[2].str();
    if (target_.length() > max_target_size)
        throw TargetTooLong();

    std::string protocol;
    if (matches[3].matched)
        protocol = lowercase(matches[3].str());
    if (protocol == "http/1.0")
        protocol_ = Protocol::HTTP_1_0;
    else if (protocol == "http/1.1")
        protocol_ = Protocol::HTTP_1_1;
    else
        throw UnsupportedProtocol();
}

void Request::parse_header_line(std::string_view line) {
    std::regex pattern(R"(([\w-]+):\s*([^\r\n]+))");
    std::match_results<std::string_view::const_iterator> matches;
    if (!std::regex_match(line.begin(), line.end(), matches, pattern))
        throw BadRequest("header format is invalid");

    std::string header = lowercase(matches[1].str());
    std::string value = trim_end(matches[2].str());

    if (header == "accept") {
        if (headers_.contains(RequestHeader::Accept))
            throw BadRequest("accept header is duplicated");
        headers_[RequestHeader::Accept] = value;
    }
    if (header == "accept-language") {
        if (headers_.contains(RequestHeader::AcceptLanguage))
            throw BadRequest("accept-language header is duplicated");
        headers_[RequestHeader::AcceptLanguage] = value;
    }
    if (header == "connection") {
        if (headers_.contains(RequestHeader::Connection))
            throw BadRequest("connection header is duplicated");
        headers_[RequestHeader::Connection] = value;
    }
    else if (header == "content-length") {
        if (headers_.contains(RequestHeader::ContentLength))
            throw BadRequest("content-length header is duplicated");
        headers_[RequestHeader::ContentLength] = value;
    }
}

// Get the value of the content-length header.
int Request::content_length() const {
    auto value = header(RequestHeader::ContentLength);
    if (value.empty())
        return 0;

    int length;
    auto last = value.data() + value.length();
    auto [ptr, ec] = std::from_chars(value.data(), last, length);
    if (ec != std::errc{} || ptr != last)
        throw BadRequest("content-length header value is invalid");

    return length;
}
