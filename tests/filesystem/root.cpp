#include "../../src/filesystem/root.h"

#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;

TEST(RootTest, JoinsPaths) {
    Root root(MockFileSystem{}, "/root");
    std::optional<File> file = root.find("/subdir");
    EXPECT_TRUE(file.has_value());
    EXPECT_EQ(file.value().path(), "/root/subdir");
}

TEST(RootTest, WhenBadChars) {
    Root root(MockFileSystem{}, "/root");
    std::optional<File> file_null = root.find("/\0null");
    std::optional<File> file_slash = root.find("/\\slash");
    EXPECT_FALSE(file_null.has_value());
    EXPECT_FALSE(file_slash.has_value());
}

TEST(RootTest, WhenNotChildDirectory) {
    Root root(MockFileSystem{}, "/path/to/root");
    std::optional<File> file = root.find("/../escaped");
    EXPECT_FALSE(file.has_value());
}


TEST(RootTest, WhenNotRegularFile) {
    MockFileSystem fs;
    fs.is_regular_file(false);

    Root root(fs, "/root");
    std::optional<File> file = root.find("/sda1");

    EXPECT_FALSE(file.has_value());
}
