#include "static-files.h"

using namespace musings::routes;
namespace fs = std::filesystem;

StaticFiles::StaticFiles(std::string_view prefix, const filesystem::Root& root) :
    prefix_(prefix), root_(root)
{}

bool StaticFiles::handle(
    http::Response& response,
    const http::Request& request)
{
    if (!request.target.path().starts_with(prefix_))
        return false;

    std::optional<filesystem::File> file = root_.find(request.target.path());
    if (!file.has_value())
        return false;

    switch (request.method) {
        case http::RequestMethod::Get:
            response.body = file.value().read();
            response.headers.content_length = response.body.length();
            response.headers.content_type = file.value().mime_type();
            break;
        case http::RequestMethod::Head:
            response.headers.content_length = file.value().size();
            response.headers.content_type = file.value().mime_type();
            break;
        case http::RequestMethod::Options:
            response.headers.allow.add(http::headers::AllowHeader::Get);
            response.headers.allow.add(http::headers::AllowHeader::Head);
            response.headers.allow.add(http::headers::AllowHeader::Options);
            break;
    }

    return true;
}
