#pragma once
#include <filesystem>

#include "route.h"
#include "../filesystem/root.h"

namespace musings::routes {
    /// Route for static files when the URI has a specific prefix.
    /// The relative file path is the URI minus the prefix.
    class StaticFiles : public web::Route {
        std::string prefix_;
        filesystem::Root root_;

    public:
        StaticFiles(std::string_view prefix, const filesystem::Root& root);

        bool handle(
            http::Response& response,
            const http::Request& request) override;
    };
}
