#include "post-viewer.h"

using namespace musings;

namespace {
    // I'll replace this later. For now just get something to compile and run.
    struct TempTransformer : markdown::UrlTransformer {
        std::string process(std::string_view input) const override {
            return std::string(input);
        }
    };
}

PostViewer::PostViewer(
    const filesystem::Root& content_root,
    const filesystem::Root& templates_root) :
    content_root_(content_root),
    parser_(TempTransformer{}),
    template_(web::Template::load(templates_root, "post.html"))
{}

bool PostViewer::handle_get(
    http::Response& response,
    const http::Request& request)
{
    auto file = find_post(request);
    if (!file.has_value())
        return false;

    auto document = parser_.parse(file->read());

    auto html = template_.render(web::ViewModel{});

    response.ok(html, "text/html");
    return true;
}

bool PostViewer::handle_head(
    http::Response& response,
    const http::Request& request)
{
    if (!handle_get(response, request))
        return false;

    response.body.clear();
    return true;
}

bool PostViewer::handle_options(
    http::Response& response,
    const http::Request& request)
{
    if (!find_post(request).has_value())
        return false;

    response.options();
    return true;
}

std::optional<filesystem::File> PostViewer::find_post(
    const http::Request& request)
{
    return content_root_.find(request.target.path() + ".md");
}
