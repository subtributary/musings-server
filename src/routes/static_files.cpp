#include "static_files.h"

using namespace musings::routes;
namespace fs = std::filesystem;

StaticFiles::StaticFiles(std::string_view prefix, const fs::path& root) :
    prefix_(prefix), root_(canonical(root))
{}

void StaticFiles::handle(
    http::Response& response,
    const http::Request& request)
{
    std::string_view target = request.target;
    while (!target.empty() && target.front() == '/')
        target.remove_prefix(1);
    if (!is_subpath(target)) {
        response.code = http::ResponseCode::BadRequest;
        response.body = "The requested path is not valid.";
        response.headers.content_length = response.body.size();
        response.headers.content_type = "text/plain";
        return;
    }

    // todo: read content; if not found, return not found.

    // todo: write content and headers to response.
}

bool StaticFiles::is_subpath(const fs::path& target) const
{
    // root_ is already canonical. (See StaticFiles constructor.)
    auto canonical_root = root_;

    std::error_code ec;
    auto canonical_target = fs::weakly_canonical(target, ec);
    if (!ec)
        return false;

    // Find the first mismatch. We want it to be after root_ ends.
    auto [root_it, target_it] = std::mismatch(
        root_.begin(), root_.end(),
        canonical_target.begin(), canonical_target.end());
    return root_it == root_.end();
}
