#include "../../src/filesystem/root.h"

#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;
using namespace std::string_literals;

TEST(RootTest, JoinsPaths) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->is_directory(true);
    Root root(fs, "/root");

    fs->is_directory(false);
    fs->is_regular_file(true);
    std::optional<File> file = root.find("/subdir");

    EXPECT_TRUE(file.has_value());
    EXPECT_EQ(file.value().path(), "/root/subdir");
}

TEST(RootTest, WhenBadChars) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->is_directory(true);
    Root root(fs, "/root");

    fs->is_directory(false);
    fs->is_regular_file(true);
    std::optional<File> colon_file = root.find("/:colon"s);
    std::optional<File> null_file = root.find("/\0null"s);
    std::optional<File> slash_file = root.find("/\\slash");

    EXPECT_FALSE(colon_file.has_value());
    EXPECT_FALSE(null_file.has_value());
    EXPECT_FALSE(slash_file.has_value());
}

TEST(RootTest, WhenNotChildDirectory) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->is_directory(true);
    Root root(fs, "/root");

    fs->is_directory(false);
    fs->is_regular_file(true);
    std::optional<File> file = root.find("/../escaped");

    EXPECT_FALSE(file.has_value());
}


TEST(RootTest, WhenNotRegularFile) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->is_directory(true);
    Root root(fs, "/root");

    fs->is_directory(false);
    fs->is_regular_file(false);
    std::optional<File> file = root.find("/sda1");

    EXPECT_FALSE(file.has_value());
}
