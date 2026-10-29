#include "../../src/app/config.h"

#include <gtest/gtest.h>
#include <nlohmann/detail/meta/std_fs.hpp>

namespace {
    /// Quick and dirty string to argc/argv converter.
    class Options {
        char* _cmd;
        std::vector<char*> _argv;
    public:
        explicit Options(const std::string& cmd) :
            _cmd(new char[cmd.size()])
        {
            std::strcpy(_cmd, cmd.c_str());

            char *start = _cmd;
            for (char *c = _cmd; *c; c++) {
                if (*c != '\x20') continue;
                *c = '\x00';
                _argv.push_back(start);
                start = c + 1;
            }

            _argv.push_back(start);
        }

        ~Options() {
            delete[] _cmd;
        }

        int argc() const { return _argv.size(); }
        char** argv() { return _argv.data(); }
    };
}

TEST(ConfigTest, HasSensibleDefaults) {
    musings::app::Config config;
    EXPECT_EQ(config.bind_address(), "127.0.0.1");
    EXPECT_EQ(config.bind_port(), 8080);
    EXPECT_EQ(config.content_path(), "./content");
    EXPECT_EQ(config.theme_path(), "./theme");
    EXPECT_FALSE(config.wants_help());
    EXPECT_EQ(config.locales().size(), 0);
}

TEST(ConfigTest, UsesDefaultsWhenNoOptions) {
    Options opts("exe");
    musings::app::Config config;
    config.loadFromArgs(opts.argc(), opts.argv());

    EXPECT_EQ(config.bind_address(), "127.0.0.1");
    EXPECT_EQ(config.bind_port(), 8080);
    EXPECT_EQ(config.content_path(), "./content");
    EXPECT_EQ(config.theme_path(), "./theme");
    EXPECT_FALSE(config.wants_help());
    EXPECT_EQ(config.locales().size(), 0);
}

TEST(ConfigTest, ParsesShortOptions) {
    Options opts("exe -p 4 -h");
    musings::app::Config config;
    config.loadFromArgs(opts.argc(), opts.argv());

    EXPECT_EQ(config.bind_port(), 4);
    EXPECT_TRUE(config.wants_help());
}

TEST(ConfigTest, ParsesLongOptions) {
    Options opts("exe --address ::2 --port 4 --content c --theme t --help");
    musings::app::Config config;
    config.loadFromArgs(opts.argc(), opts.argv());

    EXPECT_EQ(config.bind_address(), "::2");
    EXPECT_EQ(config.bind_port(), 4);
    EXPECT_EQ(config.content_path(), "c");
    EXPECT_EQ(config.theme_path(), "t");
    EXPECT_TRUE(config.wants_help());
}

TEST(ConfigTest, ThrowsOnOptionsParseError) {
    EXPECT_THROW({
        Options opts("exe --port abc");
        musings::app::Config config;
        config.loadFromArgs(opts.argc(), opts.argv());
    }, cxxopts::exceptions::exception);
}

TEST(ConfigTest, LoadsJsonLocales) {
    std::istringstream ss(R"({"locales":["en-us"]})");
    musings::app::Config config;
    config.loadFromConfig(ss);

    ASSERT_EQ(config.locales().size(), 1);
    EXPECT_EQ(config.locales()[0], "en-us");
}

TEST(ConfigTest, HandlesJsonMissingLocales) {
    std::istringstream ss("{}");
    musings::app::Config config;
    config.loadFromConfig(ss);

    EXPECT_EQ(config.locales().size(), 0);
}

TEST(ConfigTest, ThrowsOnJsonParseError) {
    EXPECT_ANY_THROW({
        std::istringstream ss("invalid");
        musings::app::Config config;
        config.loadFromConfig(ss);
    });
}