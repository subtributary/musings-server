#include "static-files.h"

using namespace musings::web;

StaticFiles::StaticFiles(std::string_view prefix, filesystem::Root root)
    : prefix_(prefix), root_(std::move(root))
{}

bool StaticFiles::handle(
    http::Response& response,
    const http::Request& request)
{
    std::string_view path = request.target.path();
    if (!path.starts_with(prefix_))
        return false;

    auto file = root_.find(path.substr(prefix_.size()));
    if (!file.has_value())
        return false;

    auto size = file->size();
    if (size > filesystem::File::max_size) {
        response.server_error("The file is too large.");
        return true;
    }

    switch (request.method) {
        case http::RequestMethod::Get:
            response.ok(file->read(), file->mime_type());
            return true;
        case http::RequestMethod::Head:
            response.ok("", file->mime_type());
            response.headers.content_length = size;
            return true;
        case http::RequestMethod::Options:
            response.options();
            return true;
    }
    throw std::logic_error("unexpected enum value");
}
