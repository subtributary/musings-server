#include "../../src/filesystem/root.h"

#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;
using namespace musings::tests::filesystem;
using namespace std::string_literals;

TEST(RootTest, JoinsPaths) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/root/subdir/file");

    Root root(fs, "/root");
    std::optional<File> file = root.find("/subdir/file");

    EXPECT_TRUE(file.has_value());
    EXPECT_EQ(file->path(), "/root/subdir/file");
}

TEST(RootTest, WhenBadChars) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/:colon");
    fs->add_file("/\0null"s);PRIVATE
    fs->add_file("/\\slash");
    Root root(fs, "/");

    std::optional<File> null_file = root.find("/\0null"s);
    std::optional<File> colon_file = root.find("/:colon");
    EXPECT_TRUE(colon_file.has_value());
    EXPECT_FALSE(null_file.has_value());

    // I don't want the filesystem to reject slashes.
    // I want it handled by musings::http::middleware::NormalPaths.
    std::optional<File> slash_file = root.find("/\\slash");
    EXPECT_FALSE(slash_file.has_value());
}

TEST(RootTest, WhenNotChildDirectory) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/escaped");
    fs->add_file("/root/subdir/file");

    Root root(fs, "/root");
    std::optional<File> file = root.find("/../escaped");

    EXPECT_FALSE(file.has_value());
}


TEST(RootTest, WhenNotRegularFile) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_directory("/root/subdir");

    Root root(fs, "/root");
    std::optional<File> file = root.find("/subdir");

    EXPECT_FALSE(file.has_value());
}
