#include "file.h"

#include <fstream>

using namespace musings::filesystem;

File::File(std::shared_ptr<const FileSystem> fs, std::filesystem::path path) :
    fs_(std::move(fs)), path_(std::move(path))
{}

std::string_view File::mime_type() const {
    // todo
    return "";
}

std::string File::read() const {
    // Assume file existence has already been verified.
    // However, consider TOCTOU and throw an exception if file operations fail.

    std::uintmax_t size = fs_->file_size(path_);
    if (size > max_size)
        throw std::runtime_error("file is too large: " + path_.string());

    std::ifstream f(path_, std::ios::binary);
    if (!f)
        throw std::runtime_error("failed to open file: " + path_.string());

    std::string content(size, '\0');
    if (!f.read(content.data(), size))
        throw std::runtime_error("failed to read file: " + path_.string());

    return content;
}

std::uintmax_t File::size() const {
    return fs_->file_size(path_);
}
