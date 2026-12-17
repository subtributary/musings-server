#include "post-viewer.h"

using namespace musings;

PostViewer::PostViewer(
    const filesystem::Root& content_root,
    const filesystem::Root& templates_root)
{
    //
}

bool PostViewer::handle_get(
    http::Response& response,
    const http::Request& request)
{
    auto file = find_post(request);
}

bool PostViewer::handle_head(
    http::Response& response,
    const http::Request& request)
{
    auto file = find_post(request);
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
    return root_.find(request.target.path() + ".md");
}
