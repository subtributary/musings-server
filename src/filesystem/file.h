#pragma once
#include <filesystem>
#include <string>
#include <string_view>

#include "filesystem.h"

namespace musings::filesystem {
    /// An existing file on the file system.
    class File {
        FileSystem fs_;
        std::filesystem::path path_;

    public:
        /// File size limit to prevent resource exhaustion.
        /// Files larger than this should be served by another program.
        static constexpr int max_size = 1 << 6;

        File(const FileSystem& fs, const std::filesystem::path& path);

        const std::filesystem::path& path() const {
            return path_;
        }

        std::string_view mime_type() const;

        std::string read() const;

        std::uintmax_t size() const;
    };
}
