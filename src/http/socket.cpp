#include "socket.h"

#include "exception.h"

using namespace musings::http;

std::string Socket::read_line(std::istream& in) {
    std::string line;
    if (!std::getline(in, line))
        throw std::runtime_error("cannot read from stream");

    if (!line.empty() && line.ends_with('\r'))
        line.pop_back();

    return line;
}

AsioSocket::AsioSocket(asio::ip::tcp::socket& socket, int buffer_size) :
    socket_(socket),
    buffer_(buffer_size)
{}

asio::awaitable<std::string> AsioSocket::read_line() {
    constexpr auto delim = "\r\n";
    co_await asio::async_read_until(socket_, buffer_, delim, asio::use_awaitable);

    std::istream in(&buffer_);
    co_return Socket::read_line(in);
}

asio::awaitable<void> AsioSocket::write(std::string_view message) {
    co_await asio::async_write(socket_, asio::buffer(message), asio::use_awaitable);
}
