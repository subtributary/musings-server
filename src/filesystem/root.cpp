#include "root.h"

#include <cassert>

#include "filesystem.h"

using namespace musings::filesystem;

namespace {
    constexpr bool has_bad_characters(std::string_view path) {
        return path.find_first_of("\0\\") != std::string_view::npos;
    }

    bool subdir(
        const std::filesystem::path& base,
        const std::filesystem::path& subject)
    {
        auto [base_end, _] = std::ranges::mismatch(base, subject);
        return base_end == base.end();
    }
}

Root::Root(const FileSystem& fs, std::string_view root) :
    fs_(fs), root_(fs.canonical(root))
{}

std::optional<File> Root::find(std::string_view path) const {
    // The path always begins with a forward slash.
    assert(!path.empty() && path.front() == '/');
    if (path.empty() || path.front() != '/')
        return std::nullopt;
    path.remove_prefix(1);

    // Check for bad chars before accessing the filesystem.
    if (has_bad_characters(path))
        return std::nullopt;

    std::error_code ec;
    auto absolute_path = fs_.canonical(root_ / path, ec);
    if (ec)
        return std::nullopt;

    if (!subdir(root_, absolute_path))
        return std::nullopt;

    if (!fs_.is_regular_file(absolute_path))
        return std::nullopt;

    return File(fs_, absolute_path);
}
