#include "static-files.h"

#include "logging.h"

using namespace musings::web;

StaticFiles::StaticFiles(std::string_view prefix, filesystem::Root root)
    : prefix_(prefix), root_(std::move(root))
{}

bool StaticFiles::handle_get(
    http::Response& response,
    const http::Request& request)
{
    if (!matches_route(request))
        return false;

    auto file = find_file(request);
    if (!file.has_value())
        return false;

    response.ok(file->read(), file->mime_type());
    return true;
}

bool StaticFiles::handle_head(
    http::Response& response,
    const http::Request& request)
{
    if (!matches_route(request))
        return false;

    auto file = find_file(request);
    if (!file.has_value())
        return false;

    response.ok("", file->mime_type());
    response.headers.content_length = file->size();
    return true;
}

bool StaticFiles::handle_options(
    http::Response& response,
    const http::Request& request)
{
    if (!matches_route(request))
        return false;

    auto file = find_file(request);
    if (!file.has_value())
        return false;

    response.options();
    return true;
}

bool StaticFiles::matches_route(const http::Request& request) {
    return request.target.path().starts_with(prefix_);
}

std::optional<musings::filesystem::File> StaticFiles::find_file(
    const http::Request& request)
{
    std::string path = request.target.path();

    // This always passes after a matches_route call.
    assert(path.length() >= prefix_.length());

    return root_.find(path.substr(prefix_.length()));
}

