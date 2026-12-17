#include "../../src/web/template.h"

#include <gtest/gtest.h>

#include "../filesystem/mock-filesystem.h"

using namespace musings::web;

TEST(TemplateTest, Empty) {
    Template tmpl("");
    EXPECT_EQ(tmpl.render(ViewModel{}), "");
}

TEST(TemplateTest, Invalid) {
    EXPECT_ANY_THROW(Template("{{"));
}

TEST(TemplateTest, Simple) {
    struct HelloVM : ViewModel {
        inja::json to_json() const override {
            return { { "name", "world" } };
        }
    };

    Template tmpl("Hello {{ name }}!");
    EXPECT_EQ(tmpl.render(HelloVM{}), "Hello world!");
}

TEST(TemplateTest, WithInclude) {
    Template tmpl("Hello {% include \"who.txt\" %}!");
    tmpl.add("who.txt", "world");
    EXPECT_EQ(tmpl.render(ViewModel{}), "Hello world!");
}

TEST(TemplateTest, DuplicateInclude) {
    Template tmpl("Hello!");
    tmpl.add("who.txt", "world");

    // This behavior depends on inja::Environment::include_template().
    // I don't care whether it throws, but I want to know if it changes.
    EXPECT_NO_THROW(tmpl.add("who.txt", "world"));
}

TEST(TemplateTest, Load) {
    using namespace musings::tests::filesystem;
    using namespace musings::filesystem;

    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/root/hello.txt");
    fs->add_file("/root/include/goodbye.txt");
    Root root(fs, "/root");

    EXPECT_NO_THROW(Template::load(root, "hello.txt"));
}