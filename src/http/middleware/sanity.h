#pragma once
#include "../middleware.h"

namespace musings::http::middleware {
    /// Ensures that the request is sane.
    class Sanity : public Middleware {
    public:
        void handle(Response& response, const Request& request) override;
    };
}

// WIP