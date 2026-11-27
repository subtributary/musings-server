#pragma once
#include "../middleware.h"

namespace musings::http::middleware {
    /// Implements persistent and non-persistent connection logic.
    ///
    /// @note This is added automatically by `Server.use_required()`.
    class Connection : public Middleware {
    public:
        void handle(Response& response, const Request& request) override;
    };
}