#pragma once
#include <memory>

#include "route.h"
#include "../http/middleware.h"

namespace musings::web {
    class Router : public http::Middleware {
        std::unique_ptr<Route> first_ = nullptr;

    public:
        /// Constructs a route and adds it to the router.
        ///
        /// @returns A pointer to the Router so that calls can be chained.
        template<typename T, typename... Args>
        requires std::constructible_from<T, Args...>
            && std::derived_from<T, Route>
        Router* add(Args&&... args) {
            auto ptr = new T(std::forward<Args>(args)...);
            add(std::unique_ptr<T>(ptr));
            return this;
        }

        void handle(
            http::Response& response,
            const http::Request& request) override;

    private:
        void add(std::unique_ptr<Route> route);
    };
}
