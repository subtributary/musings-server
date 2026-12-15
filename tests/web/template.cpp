#include "../../src/web/template.h"

#include <gtest/gtest.h>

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
