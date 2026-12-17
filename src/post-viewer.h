#pragma once
#include "filesystem/root.h"
#include "markdown/parser.h"
#include "web/route.h"
#include "web/template.h"

namespace musings {
    class PostViewer : public web::Route {
        const filesystem::Root& content_root_;
        markdown::Parser parser_;
        web::Template template_;

    public:
        PostViewer(
            const filesystem::Root& content_root,
            const filesystem::Root& templates_root);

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
