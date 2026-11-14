#pragma once
#include <regex>
#include <vector>

#include "handler.h"
#include "../http/server.h"

namespace musings::web {
    struct Route {
        std::regex pattern;
        Handler handler;
    };

    class Server : public http::Server {
        std::vector<Route> handlers_;

    public:
        explicit Server(int port) : http::Server(port) {}

        void route(const std::regex& pattern, const Handler& handler) {
            handlers_.push_back(Route {
                .pattern = pattern,
                .handler = handler,
            });
        }

    protected:
        http::Response handle(const http::Request& request) override;
    };
}
