#pragma once
#include <filesystem>
#include <optional>
#include <vector>

#include "file.h"
#include "filesystem.h"

namespace musings::filesystem {
    class Root {
        std::shared_ptr<const FileSystem> fs_;
        std::filesystem::path path_;

    public:
        explicit Root(const std::filesystem::path& path) :
            Root(std::make_shared<FileSystem>(), path)
        {}

        Root(
            std::shared_ptr<const FileSystem> fs,
            const std::filesystem::path& root);

        std::optional<File> find(std::string_view path) const;

        /// Lists regular files in a subdirectory of the root.
        std::vector<File> list_files(std::string_view path = ".") const;

        std::filesystem::path path() const {
            return path_;
        }

    private:
        std::optional<std::filesystem::path> safe_path(
            std::string_view path) const;
    };
}
