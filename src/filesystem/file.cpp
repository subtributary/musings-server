#include "file.h"

#include <format>
#include <iostream>
#include <syncstream>

using namespace musings::filesystem;

std::string_view File::mime_type() const {
    // todo
    return "";
}

std::string File::read() const {
    std::uintmax_t size = fs_->file_size(path_);
    if (size > max_size) {
        std::osyncstream(std::cerr)
            << "Refusing to read file because it is too large." << std::endl
            << " - file path: " << path_.string() << std::endl
            << " - file size: " << size << std::endl
            << " - max size: " << max_size << std::endl;
        throw std::runtime_error("file is too large");
    }

    return fs_->read(path_, size);
}
