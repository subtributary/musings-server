#include "../../src/filesystem/root.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;
using namespace musings::tests::filesystem;
using namespace std::string_view_literals;

TEST(RootTest, FindJoinsPaths) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/root/subdir/file");
    Root root(fs, "/root");

    auto file = root.find("/subdir/file");
    ASSERT_TRUE(file.has_value());
    EXPECT_EQ(file->path(), "/root/subdir/file");
}

TEST(RootTest, FindPathHasBadChars) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/:colon");
    fs->add_file("/\0null"sv);
    fs->add_file("/\\slash");
    Root root(fs, "/");

    EXPECT_TRUE(root.find("/:colon").has_value());
    EXPECT_FALSE(root.find("/\0null"sv).has_value());

    // Backslashes should not be in URL paths, but they can be in file paths.
    // Resolving this discrepancy is out of the scope of musings::filesystem.
    EXPECT_FALSE(root.find("/\\slash").has_value());
}

TEST(RootTest, FindPathEscapesRoot) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/escaped");
    fs->add_file("/root/file");
    Root root(fs, "/root");

    EXPECT_FALSE(root.find("/../escaped").has_value());
}

TEST(RootTest, FindFile) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/root/file");
    Root root(fs, "/root");

    EXPECT_TRUE(root.find("/file").has_value());
}

TEST(RootTest, FindDirectory) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_directory("/root/subdir");
    Root root(fs, "/root");

    EXPECT_FALSE(root.find("/subdir").has_value());
    EXPECT_TRUE(root.list_files("/subdir").empty());
}

TEST(RootTest, ListFiles) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/root/file");
    Root root(fs, "/root");

    auto list = root.list_files("/");
    ASSERT_FALSE(list.empty());
    EXPECT_EQ(list[0].path(), "/root/file");
}

TEST(RootTest, ListJoinsPaths) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/root/subdir/file");
    Root root(fs, "/root");

    auto list = root.list_files("/subdir");
    ASSERT_EQ(list.size(), 1);
    EXPECT_EQ(list[0].path(), "/root/subdir/file");
}

TEST(RootTest, ListPathHasBadChars) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/:colon");
    fs->add_file("/\0null"sv);
    fs->add_file("/\\slash");
    Root root(fs, "/");

    EXPECT_ANY_THROW(root.list_files("/:colon"));
    EXPECT_ANY_THROW(root.list_files("/\0null"sv));

    // Backslashes should not be in URL paths, but they can be in file paths.
    // Resolving this discrepancy is out of the scope of musings::filesystem.
    EXPECT_ANY_THROW(root.list_files("/\\slash"));
}

TEST(RootTest, ListPathEscapesRoot) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/escaped");
    fs->add_file("/root/file");
    Root root(fs, "/root");

    EXPECT_FALSE(root.find("/../escaped").has_value());
    EXPECT_ANY_THROW(root.list_files("/.."));
}
