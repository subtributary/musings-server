#pragma once
#include "../middleware.h"

namespace musings::http::middleware {
    /// Adds support for HTTP OPTIONS support.
    ///
    /// @note This is added automatically by `Server.use_required()`.
    class Options : public Middleware {
    public:
        void handle(Response& response, const Request& request) override;
    };
}