#include "session.h"

#include <iostream>
#include <syncstream>

#include "exception.h"

using namespace musings::http;
using tcp = asio::ip::tcp;

Session::Session(tcp::socket socket) :
    incoming_(Request::MAX_LENGTH),
    socket_(std::move(socket))
{}

void Session::run() {
    try {
        while (socket_.is_open()) {
            Request request = next_request();
            auto response = request.response();

            // todo: run pipelines

            response.write(socket_);

            if (!request.persistent()) {
                break;
            }
        }
    } catch (const std::exception &ex) {
        std::osyncstream(std::cerr) << "Exception: " << ex.what() << std::endl;
        throw;
    }
}

Request Session::next_request() {
    try {
        asio::read_until(socket_, incoming_, "\r\n\r\n");
    } catch (const std::length_error& ex) {
        throw Exception(Code::RequestHeaderFieldsTooLarge);
    } catch (const std::exception& ex) {
        throw Exception(Code::InternalServerError, ex.what());
    }

    return Request{std::istream(&incoming_)};
}
