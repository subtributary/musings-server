#pragma once
#include "base.h"

namespace musings::http::middleware {
    /// Adds support for HTTP HEAD requests.
    ///
    /// This middleware should be before any that modify the response.
    class Head : public Base {
    public:
        void handle(Response& response, const Request& request) override;
    };
}
