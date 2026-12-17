#include "filesystem.h"

#include <fstream>

using namespace musings::filesystem;

void FileSystem::list(
    const std::filesystem::path& path,
    std::function<void(const DirectoryEntry&)> cb) const
{
    for (auto& entry : std::filesystem::directory_iterator(path)) {
        cb({
            .path = path / entry,
            .is_directory = entry.is_directory(),
            .is_regular_file = entry.is_regular_file(),
        });
    }
}

std::string FileSystem::read(
    const std::filesystem::path& path,
    std::uintmax_t size) const
{
    std::ifstream f(path, std::ios::binary);
    if (!f)
        throw std::runtime_error("failed to open file: " + path.string());

    std::string content(size, '\0');
    if (!f.read(content.data(), size))
        throw std::runtime_error("failed to read file: " + path.string());

    return content;
}
