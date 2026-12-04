#include "file.h"

#include <format>

#include "logging.h"

using namespace musings::filesystem;

std::string_view File::mime_type() const {
    // todo
    return "";
}

std::string File::read() const {
    std::uintmax_t size = fs_->file_size(path_);
    if (size > max_size) {
        error("File is too large and will not be read.")
            .field("path", path_.string())
            .field("size", size)
            .field("max size:", max_size);
        throw std::runtime_error("file is too large");
    }

    return fs_->read(path_, size);
}
