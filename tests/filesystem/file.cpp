#include "../../src/filesystem/file.h"

#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;
using namespace musings::tests::filesystem;

TEST(FileTest, InfersMimeType) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/hello.txt", 1);

    File file(fs, "/hello.txt");
    EXPECT_EQ(file.mime_type(), "text/plain");
}

TEST(FileTest, FileIsTooLarge) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/hello.txt", File::max_size + 1);

    File file(fs, "/hello.txt");
    EXPECT_ANY_THROW(file.read());
}