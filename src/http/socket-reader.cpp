#include "socket-reader.h"

#include <asio/read_until.hpp>
#include <asio/redirect_error.hpp>
#include <asio/use_awaitable.hpp>
#include <stdexcept>

using namespace musings::http;

std::string SocketReader::read_line(std::istream& in) {
    std::string line;
    if (!std::getline(in, line))
        throw std::runtime_error("cannot read from stream");

    if (!line.empty() && line.ends_with('\r'))
        line.pop_back();

    return line;
}

AsioSocketReader::AsioSocketReader(asio::ip::tcp::socket& socket, int buffer_size) :
    socket_(socket),
    buffer_(buffer_size)
{}

asio::awaitable<void> AsioSocketReader::drain() {
    char buffer[1024];
    for (asio::error_code ec; !ec;) {
        auto completion = asio::redirect_error(asio::use_awaitable, ec);
        co_await socket_.async_read_some(asio::buffer(buffer), completion);
    }
}

asio::awaitable<std::string> AsioSocketReader::read_line() {
    constexpr auto delim = "\r\n";
    co_await asio::async_read_until(socket_, buffer_, delim, asio::use_awaitable);

    std::istream in(&buffer_);
    co_return SocketReader::read_line(in);
}
