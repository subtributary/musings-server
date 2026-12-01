#include "../src/config.h"

#include <cstring>
#include <cxxopts.hpp>
#include <gtest/gtest.h>

using namespace musings;

namespace {
    /// Quick and simple string to argc/argv converter.
    class Options {
        char command_[1001];
        std::vector<char*> args_;

    public:
        explicit Options(const char* command)
        {
            char* start = command_;
            char* dest = command_;
            const char *src = command;

            while (*src) {
                assert(src - command < sizeof(command_) - 1);
                *dest = *src;
                if (*dest == ' ') {
                    *dest = '\0';
                    args_.push_back(start);
                    start = dest + 1;
                }
                ++dest, ++src;
            }

            *dest = '\0';
            args_.push_back(start);
        }

        int argc() const { return args_.size(); }
        char** argv() { return args_.data(); }
    };
}

TEST(ConfigTest, UsesDefaultsWhenNoOptions) {
    Options opts("exe");
    Config config;
    config.load_from_args(opts.argc(), opts.argv());

    EXPECT_EQ(config.bind_address, Config::default_bind_address);
    EXPECT_EQ(config.bind_port, Config::default_bind_port);
    EXPECT_EQ(config.content_path, Config::default_content_path);
    EXPECT_EQ(config.theme_path, Config::default_theme_path);
    EXPECT_FALSE(config.wants_help);
}

TEST(ConfigTest, ParsesShortOptions) {
    Options opts("exe -p 4 -h");
    Config config;
    config.load_from_args(opts.argc(), opts.argv());

    EXPECT_EQ(config.bind_port, 4);
    EXPECT_TRUE(config.wants_help);
}

TEST(ConfigTest, ParsesLongOptions) {
    Options opts("exe --address ::2 --port 4 --content c --theme t --help");
    Config config;
    config.load_from_args(opts.argc(), opts.argv());

    EXPECT_EQ(config.bind_address, "::2");
    EXPECT_EQ(config.bind_port, 4);
    EXPECT_EQ(config.content_path, "c");
    EXPECT_EQ(config.theme_path, "t");
    EXPECT_TRUE(config.wants_help);
}

TEST(ConfigTest, ThrowsOnOptionsParseError) {
    EXPECT_THROW({
        Options opts("exe --port abc");
        Config config;
        config.load_from_args(opts.argc(), opts.argv());
    }, cxxopts::exceptions::exception);
}