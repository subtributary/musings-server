#pragma once

#include "../middleware.h"

namespace musings::http::middleware {
    /// Ensures that paths are valid and do not contain traversal characters.
    /// If the path fails the checks, the next middleware is not called,
    /// and the response is either a redirect or an error.
    ///
    /// @note This is added automatically by `Server.use_required()`.
    class NormalPaths : public Middleware {
    public:
        void handle(Response& response, const Request& request) override;
    };
}