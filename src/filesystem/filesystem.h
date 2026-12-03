#pragma once
#include <filesystem>

namespace musings::filesystem {
    /// Light virtual wrapper around std::filesystem.
    class FileSystem {
    public:
        typedef std::filesystem::path path;

        virtual ~FileSystem() = default;

        virtual path canonical(const path& p) const {
            return std::filesystem::canonical(p);
        }

        virtual path canonical(const path& p, std::error_code& ec) const {
            return std::filesystem::canonical(p, ec);
        }

        virtual std::uintmax_t file_size(const path& p) const {
            return std::filesystem::file_size(p);
        }

        virtual bool is_directory(const path& p) const {
            return std::filesystem::is_directory(p);
        }

        virtual bool is_regular_file(const path& p, std::error_code& ec) const {
            return std::filesystem::is_regular_file(p, ec);
        }
    };
}
