#pragma once
#include <filesystem>
#include <utility>

namespace musings::filesystem {
    /// Light virtual wrapper around std::filesystem.
    class FileSystem {
    public:
        virtual ~FileSystem() = default;

        virtual std::filesystem::path canonical(
            const std::filesystem::path& path) const
        {
            return std::filesystem::canonical(path);
        }

        virtual std::filesystem::path canonical(
            const std::filesystem::path& path,
            std::error_code& ec) const
        {
            return std::filesystem::canonical(path, ec);
        }

        virtual std::uintmax_t file_size(
            const std::filesystem::path& path) const
        {
            return std::filesystem::file_size(path);
        }

        virtual bool is_directory(const std::filesystem::path& path) const {
            return std::filesystem::is_directory(path);
        }

        virtual bool is_regular_file(
            const std::filesystem::path& path,
            std::error_code& ec) const
        {
            return std::filesystem::is_regular_file(path, ec);
        }

        virtual std::string read(
            const std::filesystem::path& path,
            std::uintmax_t size) const;
    };
}
