#pragma once
#include <asio.hpp>

#include "request.h"

namespace musings::http {
    class Session {
        asio::streambuf incoming_;
        asio::ip::tcp::socket socket_;
    public:
        explicit Session(asio::ip::tcp::socket socket);
        void run();
    private:
        Request next_request();
    };
}
