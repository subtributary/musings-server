#include "../../src/filesystem/file.h"

#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;
using namespace musings::tests::filesystem;

TEST(FileTest, InfersMimeType) {
    // todo
}

TEST(FileTest, FileIsTooLarge) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/hello.txt", File::max_size + 1);

    File file(fs, "/hello.txt");

    ASSERT_THROW(
        try {
            file.read();
        } catch (const std::runtime_error& ex) {
            EXPECT_STREQ(ex.what(), "file is too large");
            throw;
        },
        std::runtime_error);
}