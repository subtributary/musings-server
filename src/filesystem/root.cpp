#include "root.h"

#include <cassert>

#include "filesystem.h"
#include "logging.h"

using namespace musings::filesystem;

namespace {
    constexpr bool has_bad_characters(std::string_view path) {
        using namespace std::string_view_literals;
        return path.find_first_of("\0:\\"sv) != std::string_view::npos;
    }

    bool is_within(
        const std::filesystem::path& base,
        const std::filesystem::path& subject)
    {
        auto [base_end, _] = std::ranges::mismatch(base, subject);
        return base_end == base.end();
    }
}

Root::Root(
    std::shared_ptr<const FileSystem> fs,
    const std::filesystem::path& root)
    : fs_(std::move(fs)), root_(fs_->canonical(root))
{
    if (!fs_->is_directory(root_)) {
        error("Root path is not an accessible directory.")
            .field("path", root.string());
        throw std::runtime_error("root is not a directory");
    }
}

std::optional<File> Root::find(std::string_view path) const {
    if (!path.empty() && path.front() == '/')
        path.remove_prefix(1);

    // Check for bad chars before accessing the filesystem.
    if (has_bad_characters(path))
        return std::nullopt;

    const std::filesystem::path parsed_path(path);

    // Check for root access even before accessing the filesystem.
    if (parsed_path.has_root_name() || parsed_path.has_root_directory())
        return std::nullopt;

    std::error_code ec;
    auto absolute_path = fs_->canonical(root_ / parsed_path, ec);
    if (ec)
        return std::nullopt;

    if (!is_within(root_, absolute_path))
        return std::nullopt;

    if (!fs_->is_regular_file(absolute_path, ec) || ec)
        return std::nullopt;

    return File(fs_, absolute_path);
}
