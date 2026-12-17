#pragma once
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>

#include "filesystem.h"

namespace musings::filesystem {
    /// An existing file on the file system.
    ///
    /// @warning This class does not validate the path.
    /// Use `Root::find` to safely create a `File`.
    class File {
        std::shared_ptr<const FileSystem> fs_;
        std::filesystem::path path_;

    public:
        /// File size limit to prevent resource exhaustion.
        /// Files larger than this should be served by another program.
        static constexpr int max_size = 20'000'000;
        static_assert(std::in_range<std::string::size_type>(max_size));
        static_assert(std::in_range<std::streamsize>(max_size));

        File(std::shared_ptr<const FileSystem> fs, std::filesystem::path path)
            : fs_(std::move(fs)), path_(std::move(path))
        {}

        const std::filesystem::path& path() const {
            return path_;
        }

        /// Returns the mime type of the file based on its extension.
        /// If a mime type mapping is not defined,
        /// then "application/octet-stream" is returned.
        std::string_view mime_type() const;

        std::string read() const;

        std::uintmax_t size() const { return fs_->file_size(path_); }
    };
}
