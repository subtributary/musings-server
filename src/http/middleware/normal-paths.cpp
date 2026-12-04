#include "normal-paths.h"

#include <filesystem>
#include <ranges>

using namespace musings::http::middleware;

namespace {
    // Based on RFC 3986 §5.2.4.
    std::string remove_dot_segments(std::string_view path) {
        bool trailing_slash = path.ends_with('/');

        std::vector<std::string_view> output;
        for (auto segment : path | std::views::split('/')) {
            std::string_view seg(segment.begin(), segment.end());

            if (seg.empty() || seg == ".")
                continue;
            if (seg == "..") {
                if (!output.empty())
                    output.pop_back();
            } else
                output.push_back(seg);
        }

        std::string result;
        result.reserve(path.size());

        for (std::string_view segment : output) {
            result += '/';
            result += segment;
        }

        if (result.empty() || trailing_slash)
            result += '/';

        return result;
    }
}

void NormalPaths::handle(Response& response, const Request& request) {
    if (request.target.raw().empty()) {
        response.bad_request("target is empty");
        return;
    }

    const std::string& path = request.target.path();
    if (path.empty()) {
        response.bad_request("target path is empty");
        return;
    }
    if (!path.starts_with('/')) {
        response.bad_request("target does not begin with a slash");
        return;
    }

    std::string normal = remove_dot_segments(path);
    if (path != normal) {
        Uri target = request.target;
        target.path(normal);
        response.redirect(target.to_string());
        return;
    }

    next(response, request);
}
