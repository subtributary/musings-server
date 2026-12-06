#pragma once
#include <filesystem>

#include "route.h"
#include "../filesystem/root.h"

namespace musings::web {
    /// Route for static files.
    ///
    /// When the URI has a matching prefix,
    /// this route attempts to serve the file at the calculated file path.
    /// The file path is the URI without its prefix appended to the root.
    /// If the file does not exist, then this route does nothing.
    class StaticFiles : public Route {
        std::string prefix_;
        filesystem::Root root_;

    public:
        StaticFiles(std::string_view prefix, filesystem::Root root);

        bool handle(
            http::Response& response,
            const http::Request& request) override;
    };
}
