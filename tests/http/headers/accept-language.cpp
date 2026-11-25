#include "../../../src/http/headers/accept-language.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http::headers;

TEST(AcceptLanguageHeaderTest, ClearResetsHeader) {
    {
        AcceptLanguageHeader header;
        header.parse("en");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
    {
        AcceptLanguageHeader header;
        header.parse("en-US;q=1.1"); // invalid
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
}

TEST(AcceptLanguageHeaderTest, ParseWithSingleValue) {
    AcceptLanguageHeader header;
    header.parse("en-US");
    EXPECT_TRUE(header.valid());
    EXPECT_THAT(header.values(), testing::ElementsAre(
        AcceptLanguageHeader::Value {.locale = "en-US", .quality = 1.0f}
    ));
}

TEST(AcceptLanguageHeaderTest, ParseWithQValue) {
    AcceptLanguageHeader header;
    header.parse("en-US;q=0.5");
    EXPECT_TRUE(header.valid());
    EXPECT_THAT(header.values(), testing::UnorderedElementsAre(
        AcceptLanguageHeader::Value {.locale = "en-US", .quality = 0.5f}
    ));
}

TEST(AcceptLanguageHeaderTest, ParseWithMultipleLocales) {
    AcceptLanguageHeader header;
    header.parse("en;q=1,en-US;q=0.5");
    EXPECT_TRUE(header.valid());
    EXPECT_THAT(header.values(), testing::UnorderedElementsAre(
        AcceptLanguageHeader::Value {.locale = "en", .quality = 1.0f},
        AcceptLanguageHeader::Value {.locale = "en-US", .quality = 0.5f}
    ));
}

TEST(AcceptLanguageHeaderTest, ParseTwiceAppendsValues) {
    AcceptLanguageHeader header;
    header.parse("en;q=1");
    header.parse("en-US;q=0.5");
    EXPECT_TRUE(header.valid());
    EXPECT_THAT(header.values(), testing::UnorderedElementsAre(
        AcceptLanguageHeader::Value {.locale = "en", .quality = 1.0f},
        AcceptLanguageHeader::Value {.locale = "en-US", .quality = 0.5f}
    ));
}

TEST(AcceptLanguageHeaderTest, ParseTrimsSpaces) {
    AcceptLanguageHeader header;
    header.parse("en, fr");
    EXPECT_TRUE(header.valid());
    EXPECT_THAT(header.values(), testing::UnorderedElementsAre(
        AcceptLanguageHeader::Value {.locale = "en"},
        AcceptLanguageHeader::Value {.locale = "fr"}
    ));
}

TEST(AcceptLanguageHeaderTest, InvalidIfQualityOutOfRange) {
    {
        AcceptLanguageHeader header;
        header.parse("en;q=-0.1");
        EXPECT_FALSE(header.valid());
    }
    {
        AcceptLanguageHeader header;
        header.parse("en;q=1.1");
        EXPECT_FALSE(header.valid());
    }
}

TEST(AcceptLanguageHeaderTest, InvalidIfQualityNotNumber) {
    {
        AcceptLanguageHeader header;
        header.parse("en;q=top");
        EXPECT_FALSE(header.valid());
    }
    {
        AcceptLanguageHeader header;
        header.parse("en;q=0.5f");
        EXPECT_FALSE(header.valid());
    }
}

TEST(AcceptLanguageHeaderTest, ChooseWhenWildcard) {
    std::vector<std::string> options{"ko", "en"};
    AcceptLanguageHeader header;
    header.parse("*");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "ko");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenExactMatch) {
    std::vector<std::string> options{"en", "en-US"};
    AcceptLanguageHeader header;
    header.parse("en-US");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "en-US");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenExactMatchDifferentCase) {
    std::vector<std::string> options{"en", "en-US"};
    AcceptLanguageHeader header;
    header.parse("EN-US");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "en-US");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenChildRequested) {
    std::vector<std::string> options{"en", "en-US"};
    AcceptLanguageHeader header;
    header.parse("en-US-u-ca-gregory");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "en-US");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenParentRequested) {
    std::vector<std::string> options{"en-GB", "en-US"};
    AcceptLanguageHeader header;
    header.parse("en");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "en-GB");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenExactMatchQualityDiffers) {
    std::vector<std::string> options{"en", "fr"};
    AcceptLanguageHeader header;
    header.parse("fr;q=0.9,en;q=0.8");
    EXPECT_EQ(header.choose(options), "fr");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenExactMatchZero) {
    std::vector<std::string> options{"en-US", "en-GB"};
    AcceptLanguageHeader header;
    header.parse("en;q=1,en-US;q=0");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "en-GB");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenParentMatchZero) {
    std::vector<std::string> options{"en-US", "fr"};
    AcceptLanguageHeader header;
    header.parse("en;q=0,*;q=0.5");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "fr");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenNoMatch) {
    std::vector<std::string> options{"en", "fr"};
    AcceptLanguageHeader header;
    header.parse("ko");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenEmptyRequest) {
    std::vector<std::string> options{"en", "fr"};
    AcceptLanguageHeader header;
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "");
}

TEST(AcceptLanguageHeaderTest, ChooseWhenEmptyOptions) {
    std::vector<std::string> options{};
    AcceptLanguageHeader header;
    header.parse("ko");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.choose(options), "");
}
