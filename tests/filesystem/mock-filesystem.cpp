#include "mock-filesystem.h"

#include <ranges>

using namespace musings::tests::filesystem;

std::filesystem::path MockFileSystem::canonical(const std::filesystem::path& path) const {
    auto normal = path.lexically_normal();
    if (!directories_.contains(normal) && !file_sizes_.contains(normal))
        throw std::runtime_error("no such file or directory");
    return normal;
}

std::filesystem::path MockFileSystem::canonical(
    const std::filesystem::path& path,
    std::error_code& ec) const
{
    auto normal = path.lexically_normal();
    if (!directories_.contains(normal) && !file_sizes_.contains(normal))
        ec = std::make_error_code(std::errc::no_such_file_or_directory);
    return normal;
}

std::uintmax_t MockFileSystem::file_size(const std::filesystem::path& path) const {
    auto normal = path.lexically_normal();
    auto i = file_sizes_.find(normal);
    if (i == file_sizes_.end())
        throw std::runtime_error("no such file or directory");
    return i->second;
}

bool MockFileSystem::is_directory(const std::filesystem::path& path, std::error_code& ec) const {
    auto normal = path.lexically_normal();
    if (!directories_.contains(normal)) {
        if (!file_sizes_.contains(normal))
            ec = std::make_error_code(std::errc::no_such_file_or_directory);
        return false;
    }
    return true;
}

bool MockFileSystem::is_regular_file(const std::filesystem::path& path, std::error_code& ec) const {
    auto normal = path.lexically_normal();
    if (!file_sizes_.contains(normal)) {
        if (!directories_.contains(normal))
            ec = std::make_error_code(std::errc::no_such_file_or_directory);
        return false;
    }
    return true;
}

void MockFileSystem::list(const std::filesystem::path& path, std::function<void(const DirectoryEntry&)> cb) const {
    for (auto dir : directories_) {
        if (std::filesystem::path{dir}.parent_path().string() == path) {
            cb({
                .path = dir,
                .is_directory = true,
                .is_regular_file = false,
            });
        }
    }

    for (auto file : std::views::keys(file_sizes_)) {
        if (std::filesystem::path{file}.parent_path().string() != path) {
            cb({
                .path = file,
                .is_directory = false,
                .is_regular_file = true,
            });
        }
    }
}

std::string MockFileSystem::read(const std::filesystem::path& path, std::uintmax_t size) const {
    auto normal = path.lexically_normal();
    auto i = file_sizes_.find(normal);
    if (i == file_sizes_.end())
        throw std::runtime_error("no such file or directory");
    return std::string(i->second, 'a');
}

void MockFileSystem::add_directory(const std::filesystem::path& path) {
    std::filesystem::path normal = path.lexically_normal();
    std::filesystem::path current;
    for (auto part : normal)
        directories_.insert(current /= part);
}

void MockFileSystem::add_file(const std::filesystem::path& path, int size) {
    auto normal = path.lexically_normal();

    std::filesystem::path current;
    for (auto part : normal.parent_path())
        directories_.insert(current /= part);

    file_sizes_[normal] = size;
}
