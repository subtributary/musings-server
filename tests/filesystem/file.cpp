#include "../../src/filesystem/file.h"

#include <gtest/gtest.h>

#include "mock-filesystem.h"

using namespace musings::filesystem;

TEST(FileTest, InfersMimeType) {
    // tbd
}

TEST(FileTest, FileIsTooLarge) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->is_regular_file(true);
    fs->file_size(File::max_size + 1);

    File file(fs, "/path");

    ASSERT_THROW(
        try {
            file.read();
        } catch (const std::runtime_error& ex) {
            EXPECT_STREQ(ex.what(), "file is too large: /path");
            throw;
        },
        std::runtime_error);
}