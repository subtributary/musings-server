#include "server.h"

#include <iostream>

#include "request.h"
#include "response.h"

using namespace musings::http;
using tcp = asio::ip::tcp;

namespace {
    bool persistent(const Request &request) {
        auto headers = request.headers();

        auto connection_header = headers.find("Connection");
        if (connection_header != headers.end() && connection_header->second == "close") {
            return false;
        }

        return true;
    }
}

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
    asio::streambuf incoming(Request::MAX_LENGTH);
    asio::streambuf outgoing;

    while (socket.is_open()) {
        try {
            asio::read_until(socket, incoming, "\r\n\r\n");
        } catch (const std::length_error& ex) {
            std::cerr << ex.what();
            Response()
                .code(Code::RequestHeaderFieldsTooLarge)
                .body("Request size is too large.")
                .write(std::ostream(&outgoing));
            asio::write(socket, outgoing);
            break;
        } catch (const std::exception &ex) {
            Response()
                .code(Code::InternalServerError)
                .body(ex.what())
                .write(std::ostream(&outgoing));
            asio::write(socket, outgoing);
            break;
        }

        // todo:
        // I think I do need a separate session class for this.
        // For error handling easiness.

        Request request{std::istream(&incoming)};

        auto request = Request::from_socket(socket);
        // Response response

        // call middleware / pipeline

        if (!persistent(request)) break;
    }
}
