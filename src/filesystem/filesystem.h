#pragma once
#include <filesystem>
#include <functional>
#include <vector>

namespace musings::filesystem {
    /// Thin virtual wrapper around std::filesystem.
    class FileSystem {
    public:
        struct DirectoryEntry {
            std::filesystem::path path;
            bool is_directory;
            bool is_regular_file;
        };

        virtual ~FileSystem() = default;

        virtual std::filesystem::path canonical(
            const std::filesystem::path& path) const
        {
            return std::filesystem::canonical(path);
        }

        virtual std::uintmax_t file_size(
            const std::filesystem::path& path) const
        {
            return std::filesystem::file_size(path);
        }

        virtual bool is_directory(
            const std::filesystem::path& path,
            std::error_code& ec) const
        {
            return std::filesystem::is_directory(path, ec);
        }

        virtual bool is_regular_file(
            const std::filesystem::path& path,
            std::error_code& ec) const
        {
            return std::filesystem::is_regular_file(path, ec);
        }

        virtual void list(
            const std::filesystem::path& path,
            std::function<void(const DirectoryEntry&)> cb) const;

        virtual std::string read(
            const std::filesystem::path& path,
            std::uintmax_t size) const;

        virtual std::filesystem::path weakly_canonical(
            const std::filesystem::path& path,
            std::error_code& ec) const
        {
            return std::filesystem::weakly_canonical(path, ec);
        }
    };
}
