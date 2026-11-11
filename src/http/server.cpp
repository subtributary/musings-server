#include "server.h"

#include "exception.h"
#include "request.h"
#include "response.h"
#include "socket-reader.h"
#include "socket-writer.h"

using namespace musings::http;
using tcp = asio::ip::tcp;

Server::Server(int port, RequestHandler handler) :
    acceptor_(context_, tcp::endpoint(tcp::v4(), port)),
    handler_(handler)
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
        while (reader) {
            Request request = co_await Request::read(reader);

            Response response = handler_(request);
            co_await response.write(writer);

            if (!request.persistent())
                break;
        }
    } catch (BadRequest ex) {
        request_exception = ex;
        // We will handle the exception outside the try block,
        // because we cannot use `co_await` within a handler.
    }

    if (request_exception.has_value()) {
        auto response = request_exception.value().to_response();
        co_await response.write(writer);
    }
}
