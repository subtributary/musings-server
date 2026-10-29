#include "request.h"

#include <regex>

using namespace musings::http;
using tcp = asio::ip::tcp;

namespace {
    std::string lowercase(std::string value) {
        std::ranges::transform(value, value.begin(), [](unsigned char c) {
            return std::tolower(c);
        });
        return value;
    }
}

Request::Request(tcp::socket& socket, asio::streambuf& buffer) {
    assert(buffer.capacity() == max_message_size);

    try {
        asio::read_until(socket, buffer, "\r\n\r\n");
    } catch (std::length_error) {
        throw RequestTooLong();
    }

    std::istream in(&buffer);
    read(in);
}

Request::Request(std::istream& in) {
    read(in);
}

void Request::read(std::istream& in) {
    read_start_line(in);
    read_headers(in);
    read_body(in);
}

void Request::read_start_line(std::istream& in) {
    std::string start_line;
    std::getline(in, start_line);

    std::regex pattern(R"((\w+) (\w+)(?: ([\w\d\.\\])))");
    std::smatch matches;
    if (!std::regex_match(start_line, matches, pattern))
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

void Request::read_headers(std::istream& in) {
    std::regex pattern(R"((\w+):\s*(\w+)\s*)");

    do {
        std::string field_line;
        std::getline(in, field_line);
        if (field_line.length() == 0)
            break;

        std::smatch matches;
        if (!std::regex_match(field_line, matches, pattern))
            throw BadRequest("header format is invalid");

        std::string header = lowercase(matches[1].str());
        std::string value = matches[2].str();

        if (header == "accept")
            headers_[RequestHeader::Accept] = value;
        if (header == "accept-language")
            headers_[RequestHeader::AcceptLanguage] = value;
        if (header == "connection")
            headers_[RequestHeader::Connection] = value;
        else if (header == "content-length")
            headers_[RequestHeader::ContentLength] = value;

    } while (!in.eof());
}

void Request::read_body(std::istream& in) {
    std::string_view content_length = header(RequestHeader::ContentLength);
    if (content_length.empty())
        return;

    int length;
    auto first = content_length.data();
    auto last = content_length.data() + content_length.length();
    auto [ptr, ec] = std::from_chars(first, last, length);
    if (ec != std::errc{} || ptr != last)
        throw BadRequest("content-length header value is invalid");

    // Do not support requests with a body.
    if (length > 0)
        throw BodyTooLong();
}
