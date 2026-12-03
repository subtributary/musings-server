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
        explicit Root(std::string_view root) :
            Root(std::make_shared<FileSystem>(), root)
        {}

        Root(std::shared_ptr<const FileSystem> fs, std::string_view root);

        std::optional<File> find(std::string_view path) const;
    };
}
