#pragma once
#include <vector>

#include "middleware.h"
#include "../http/server.h"

namespace musings::web {
    class Server : public http::Server {
        std::vector<Middleware> middlewares_;

    public:
        explicit Server(int port) : http::Server(port) {}

        void use(const Middleware& middleware);

    protected:
        http::Response handle(const http::Request& request) override;
    };
}
