#include "root.h"

#include "filesystem.h"
#include "logging.h"

using namespace musings::filesystem;
using namespace std::string_view_literals;

Root::Root(
    std::shared_ptr<const FileSystem> fs,
    const std::filesystem::path& root)
    : fs_(std::move(fs)), root_(fs_->canonical(root))
{
    if (std::error_code ec; !fs_->is_directory(root_, ec) || ec) {
        error("The path is not an accessible directory.")
            .field("path", root.string());
        throw std::runtime_error("root is not a directory");
    }
}

std::optional<File> Root::find(std::string_view path) const {
    auto safe = safe_path(path);
    if (!safe)
        return std::nullopt;

    if (std::error_code ec; !fs_->is_regular_file(*safe, ec) || ec)
        return std::nullopt;

    return File(fs_, *safe);
}

std::vector<File> Root::list_files(std::string_view path) const {
    auto safe = safe_path(path);
    if (!safe) {
        error("An unsafe or invalid path was given for directory listing.")
            .field("root", root_.string())
            .field("path", path);
        throw std::runtime_error("path is unsafe or invalid");
    }

    if (std::error_code ec; !fs_->is_directory(*safe, ec) || ec) {
        error("A non-directory path was given for directory listing.")
            .field("root", root_.string())
            .field("path", path);
        throw std::runtime_error("path is not a directory");
    }

    std::vector<File> results;
    fs_->list(*safe, [&](const FileSystem::DirectoryEntry& entry) {
        if (entry.is_regular_file)
            results.emplace_back(fs_, entry.path);
    });
    return results;
}

std::optional<std::filesystem::path> Root::safe_path(
    std::string_view path) const
{
    if (!path.empty() && path.front() == '/')
        path.remove_prefix(1);

    // Verify no bad characters.
    if (path.find_first_of("\0\\"sv) != std::string_view::npos)
        return std::nullopt;

    // Verify no root path.
    const std::filesystem::path parsed_path(path);
    if (parsed_path.has_root_name() || parsed_path.has_root_directory())
        return std::nullopt;

    // Resolve path. This may access the filesystem.
    std::error_code ec;
    auto absolute_path = fs_->canonical(root_ / parsed_path, ec);
    if (ec)
        return std::nullopt;

    // Verify path is beneath root.
    auto root_end = std::ranges::mismatch(root_, absolute_path).in1;
    if (root_end != root_.end())
        return std::nullopt;

    return absolute_path;
}
