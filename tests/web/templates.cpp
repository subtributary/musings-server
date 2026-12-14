#include "../../src/web/templates.h"

#include <gtest/gtest.h>

using namespace musings::web;

TEST(TemplatesTest, Empty) {
    Templates templates;
    templates.add("", "");
    EXPECT_EQ(templates.render("", ViewModel{}), "");
}

TEST(TemplatesTest, Duplicate) {
    Templates templates;
    templates.add("", "");
    EXPECT_ANY_THROW(templates.add("", ""));
}

TEST(TemplatesTest, Invalid) {
    Templates templates;
    ASSERT_ANY_THROW(templates.add("", "{{"));
}

TEST(TemplatesTest, Simple) {
    struct HelloVM : ViewModel {
        inja::json to_json() const override {
            return { { "name", "world" } };
        }
    };

    Templates templates;
    templates.add("", "Hello {{ name }}!");
    EXPECT_EQ(templates.render("", HelloVM{}), "Hello world!");
}
