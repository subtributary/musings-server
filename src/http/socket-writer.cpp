#include "socket-writer.h"

#include <asio/use_awaitable.hpp>
#include <asio/write.hpp>

using namespace musings::http;

AsioSocketWriter::AsioSocketWriter(asio::ip::tcp::socket& socket) :
    socket_(socket)
{}

asio::awaitable<void> AsioSocketWriter::write(std::string_view message) {
    co_await asio::async_write(socket_, asio::buffer(message), asio::use_awaitable);
}
