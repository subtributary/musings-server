#include "mock-filesystem.h"

#include <ranges>

using namespace musings::tests::filesystem;

namespace {
    std::string path_key(const std::filesystem::path& path) {
        std::string normal = path.lexically_normal();
        if (!normal.empty() && normal.ends_with('/'))
            normal.erase(normal.size() - 1);
        return normal;
    }
}

std::filesystem::path MockFileSystem::canonical(const std::filesystem::path& path) const {
    std::string key = path_key(path);
    if (!directories_.contains(key) && !file_sizes_.contains(key))
        throw std::runtime_error("no such file or directory");
    return path.lexically_normal();
}

std::filesystem::path MockFileSystem::canonical(
    const std::filesystem::path& path,
    std::error_code& ec) const
{
    std::string key = path_key(path);
    if (!directories_.contains(key) && !file_sizes_.contains(key))
        ec = std::make_error_code(std::errc::no_such_file_or_directory);
    return path.lexically_normal();
}

std::uintmax_t MockFileSystem::file_size(const std::filesystem::path& path) const {
    auto i = file_sizes_.find(path_key(path));
    if (i == file_sizes_.end())
        throw std::runtime_error("no such file or directory");
    return i->second;
}

bool MockFileSystem::is_directory(const std::filesystem::path& path, std::error_code& ec) const {
    std::string key = path_key(path);
    if (!directories_.contains(key)) {
        if (!file_sizes_.contains(key))
            ec = std::make_error_code(std::errc::no_such_file_or_directory);
        return false;
    }
    return true;
}

bool MockFileSystem::is_regular_file(const std::filesystem::path& path, std::error_code& ec) const {
    std::string key = path_key(path);
    if (!file_sizes_.contains(key)) {
        if (!directories_.contains(key))
            ec = std::make_error_code(std::errc::no_such_file_or_directory);
        return false;
    }
    return true;
}

void MockFileSystem::list(const std::filesystem::path& path, std::function<void(const DirectoryEntry&)> cb) const {
    std::string key = path_key(path);

    for (auto dir : directories_) {
        auto parent = std::filesystem::path{dir}.parent_path();
        if (path_key(parent) == key) {
            cb({
                .path = dir,
                .is_directory = true,
                .is_regular_file = false,
            });
        }
    }

    for (auto file : std::views::keys(file_sizes_)) {
        auto parent = std::filesystem::path{file}.parent_path();
        if (path_key(parent) == key) {
            cb({
                .path = file,
                .is_directory = false,
                .is_regular_file = true,
            });
        }
    }
}

std::string MockFileSystem::read(const std::filesystem::path& path, std::uintmax_t size) const {
    auto i = file_sizes_.find(path_key(path));
    if (i == file_sizes_.end())
        throw std::runtime_error("no such file or directory");
    return std::string(i->second, 'a');
}

void MockFileSystem::add_directory(const std::filesystem::path& path) {
    std::filesystem::path current;
    for (auto part : path.lexically_normal())
        directories_.insert(path_key(current /= part));
}

void MockFileSystem::add_file(const std::filesystem::path& path, int size) {
    std::filesystem::path current;
    for (auto part : path.lexically_normal().parent_path())
        directories_.insert(path_key(current /= part));

    file_sizes_[path_key(path)] = size;
}
