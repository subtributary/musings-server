#pragma once

#include "../../src/filesystem/filesystem.h"

class MockFileSystem : public musings::filesystem::FileSystem {
    bool is_regular_file_ = true;
    std::uintmax_t file_size_ = 1;

public:
    path canonical(const path& p) const override {
        return p;
    }

    path canonical(const path&p, std::error_code& ec) const override {
        return p;
    }

    std::uintmax_t file_size(const path& p) const override {
        return file_size_;
    }

    bool is_regular_file(const path& p) const override {
        return is_regular_file_;
    }

    /// Set the return value of `file_size(path)`.
    void file_size(std::uintmax_t size) {
        file_size_ = size;
    }

    /// Set the return value of `is_regular_file(path)`.
    void is_regular_file(bool value) {
        is_regular_file_ = value;
    }
};