#pragma once

#include <map>
#include <set>

#include "../../src/filesystem/filesystem.h"

namespace musings::tests::filesystem {
    class MockFileSystem : public musings::filesystem::FileSystem {
        std::set<std::string> directories_;
        std::map<std::string, int> file_sizes_;

    public:
        std::filesystem::path canonical(const std::filesystem::path& path) const override;
        std::uintmax_t file_size(const std::filesystem::path& path) const override;
        bool is_directory(const std::filesystem::path& path, std::error_code& ec) const override;
        bool is_regular_file(const std::filesystem::path& path, std::error_code& ec) const override;
        void list(const std::filesystem::path& path, std::function<void(const DirectoryEntry&)> cb) const override;
        std::string read(const std::filesystem::path& path, std::uintmax_t size) const override;
        std::filesystem::path weakly_canonical(const std::filesystem::path& path, std::error_code& ec) const override;

        void add_directory(const std::filesystem::path& path);
        void add_file(const std::filesystem::path& path, int size = 0);
    };
}