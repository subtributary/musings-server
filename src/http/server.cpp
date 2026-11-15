#include "server.h"

#include <iostream>

#include "exception.h"
#include "middlewares/base.h"
#include "request.h"
#include "response.h"
#include "socket-reader.h"
#include "socket-writer.h"

using namespace musings::http;
using namespace musings::shared;
using tcp = asio::ip::tcp;

Server::Server(int port) :
    acceptor_(context_, tcp::endpoint(tcp::v4(), port))
{
    asio::co_spawn(context_, listen(), asio::detached);
}

void Server::run() {
    context_.run();
}

asio::awaitable<void> Server::listen() {
    while (true) {
        auto socket = co_await acceptor_.async_accept(asio::use_awaitable);
        asio::co_spawn(
            socket.get_executor(),
            session(std::move(socket)),
            asio::detached
        );
    }
}

asio::awaitable<void> Server::session(asio::ip::tcp::socket socket) {
    AsioSocketReader reader(socket, Request::max_line_size);
    AsioSocketWriter writer(socket);

    std::optional<BadRequest> request_exception;

    try {
        co_await session_loop(reader, writer);
    } catch (const BadRequest& ex) {
        std::cerr << std::format("Request cannot be parsed: {}", ex.what());
        request_exception = ex;
    } catch (const std::exception& ex) {
        std::cerr << std::format("Unhandled exception in session loop: {}", ex.what());
        throw;
    }

    // Handled outside the catch so we can co_await.
    if (request_exception.has_value()) {
        auto response = request_exception.value().to_response();
        co_await response.write(writer);
    }

    // Graceful shutdown.
    try {
        socket.shutdown(tcp::socket::shutdown_send);
        co_await reader.drain();
        socket.close();
    } catch (const std::exception& ex) {
        std::cerr << std::format("Unhandled exception in session shutdown: {}", ex.what());
        throw;
    }
}

asio::awaitable<void> Server::session_loop(
    AsioSocketReader& reader,
    AsioSocketWriter& writer)
{
    while (true) {
        auto request = co_await Request::read(reader);
        if (!request.has_value())
            break;

        Response response = handle(request.value());
        co_await response.write(writer);

        if (!request.value().persistent() || response.closing())
            break;
    }
}

void Server::use(std::unique_ptr<Middleware>&& middleware) {
    if (first_ == nullptr) {
        first_ = std::move(middleware);
        return;
    }

    // There aren't many middlewares, so a linear search for the end is fine.
    Middleware* last = first_.get();
    while (last->next_ != nullptr)
        last = last->next_.get();

    last->next_ = std::move(middleware);
}
