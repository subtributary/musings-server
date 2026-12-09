#pragma once
#include "filesystem/root.h"
#include "web/route.h"

namespace musings {
    class PostViewer : public web::Route {
        filesystem::Root root_;

    public:
        PostViewer(filesystem::Root root) : root_(std::move(root)) {}

    protected:
        bool handle_get(
            http::Response& response,
            const http::Request& request) override;
        bool handle_head(
            http::Response& response,
            const http::Request& request) override;
        bool handle_options(
            http::Response& response,
            const http::Request& request) override;

    private:
        std::optional<filesystem::File> find_post(
            const http::Request& request);
    };
}
