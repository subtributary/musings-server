#pragma once
#include "../enums.h"
#include "../middleware.h"
#include "../request.h"
#include "../response.h"

namespace musings::http::middleware {
    /// Adds support for HTTP HEAD requests.
    ///
    /// This middleware should be before any that modify the response.
    class Head : public Middleware {
    public:
        void handle(Response& response, const Request& request) override {
            next(response, request);
            if (request.method() == Method::HEAD)
                response.body("");
        }
    };
}
