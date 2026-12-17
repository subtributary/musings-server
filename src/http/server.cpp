#include "server.h"

#include <asio/co_spawn.hpp>
#include <asio/detached.hpp>
#include <asio/use_awaitable.hpp>
#include <optional>

#include "exceptions.h"
#include "logging.h"
#include "middleware.h"
#include "request.h"
#include "response.h"
#include "socket-reader.h"
#include "socket-writer.h"

using namespace musings::http;
using namespace musings::shared;
using tcp = asio::ip::tcp;

Server::Server(std::string_view address, int port) :
    acceptor_(context_, tcp::endpoint(asio::ip::make_address(address), port))
{
    asio::co_spawn(context_, listen(), asio::detached);
}

Response Server::handle(const Request& request) const {
    Response response;
    response.protocol = request.protocol;

    if (first_ != nullptr)
        first_->handle(response, request);

    return std::move(response);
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
        while (true) {
            auto request = co_await Request::read(reader);
            if (!request.has_value())
                break;

            info("Request received and parsed.")
                .field("method", to_string(request->method))
                .field("target", request->target.raw());

            Response response = handle(request.value());
            co_await response.write(writer);

            info("Response sent.")
                .field("code", to_string(response.code));

            if (!request.value().persistent() || response.closing())
                break;
        }
    } catch (const BadRequest& ex) {
        error("The request could not be parsed.")
            .field("what()", ex.what());
        request_exception = ex;
    } catch (const std::exception& ex) {
        error("An unhandled exception was encountered in the session loop.")
            .field("what()", ex.what());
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
        error("An unhandled exception was encountered during session shutdown.")
            .field("what()", ex.what());
        throw;
    }
}

void Server::use(std::unique_ptr<Middleware> middleware) {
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
