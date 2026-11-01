#include "server.h"

#include "exception.h"
#include "request.h"
#include "response.h"

using namespace musings::http;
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
        asio::co_spawn(socket.get_executor(), session(std::move(socket)), asio::detached);
    }
}

asio::awaitable<void> Server::session(tcp::socket socket) {
    AsioSocket socket(socket, Request::max_line_size);

    try {
        while (socket) {
            Request request = co_await Request::read(socket);
            Response response(request);

            // todo: run pipelines

            co_await response.write(socket);

            // todo: if not persistent, break
        }
    } catch (BadRequest ex) {
        Response response;
        response.write(socket):
    }
}
