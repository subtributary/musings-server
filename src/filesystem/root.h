#pragma once
#include <filesystem>
#include <optional>

#include "file.h"
#include "filesystem.h"

namespace musings::filesystem {
    class Root {
        std::shared_ptr<const FileSystem> fs_;
        std::filesystem::path root_;

    public:
        explicit Root(const std::filesystem::path& path) :
            Root(std::make_shared<FileSystem>(), path)
        {}

        Root(
            std::shared_ptr<const FileSystem> fs,
            const std::filesystem::path& root);

        std::optional<File> find(std::string_view path) const;
    };
}
