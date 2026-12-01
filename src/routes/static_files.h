#pragma once
#include <filesystem>

#include "../http/middleware.h"

namespace musings::routes {
    class StaticFiles : public http::Middleware {
        std::string prefix_;
        std::filesystem::path root_;

    public:
        /// Creates a route for static files inside a root path when the URI
        /// has the specified prefix. The relative file path is the URI minus
        /// the prefix.
        StaticFiles(
            std::string_view prefix,
            const std::filesystem::path& root);

        void handle(
            http::Response& response,
            const http::Request& request) override;

    private:
        bool is_subpath(const std::filesystem::path& target) const;
    };
}
