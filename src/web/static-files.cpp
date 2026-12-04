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
    path.remove_prefix(prefix_.size());

    std::optional<filesystem::File> file = root_.find(path);
    if (!file.has_value())
        return false;

    auto size = file->size();
    if (size > filesystem::File::max_size) {
        response.code = http::ResponseCode::InternalServerError;
        response.body = "file is too large";
        response.headers.content_length = response.body.length();
        response.headers.content_type = "text/plain";
        return true;
    }

    switch (request.method) {
        case http::RequestMethod::Get:
            response.body = file->read();
            response.headers.content_length = response.body.length();
            response.headers.content_type = file->mime_type();
            break;
        case http::RequestMethod::Head:
            response.headers.content_length = size;
            response.headers.content_type = file->mime_type();
            break;
        case http::RequestMethod::Options:
            response.headers.allow.add(http::headers::AllowHeader::Get);
            response.headers.allow.add(http::headers::AllowHeader::Head);
            response.headers.allow.add(http::headers::AllowHeader::Options);
            break;
        default:
            throw std::logic_error("unexpected enum value");
    }

    return true;
}
