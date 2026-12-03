#include "../../src/http/request.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "wait.h"
#include "../../src/http/exceptions.h"
#include "../../src/http/socket-reader.h"

using namespace musings::http;

namespace {
    class MockSocketReader : public SocketReader {
        std::stringstream stream_;
    public:
        explicit MockSocketReader(const std::string& data) : stream_(data) {}

        explicit operator bool() const override { return !!stream_; }

        asio::awaitable<void> drain() override {
            stream_.clear();
            co_return;
        }

        asio::awaitable<std::string> read_line() override {
            co_return SocketReader::read_line(stream_);
        }
    };
}

/*
 * These tests are organized by the part of the HTTP message being tested.
 *
 *  0. Whole / general
 *  1. Start line (method target protocol)
 *  2. Headers
 *  3. Body
 */

TEST(RequestTest, SupportsCRNL) {
    MockSocketReader in("GET / HTTP/1.0\r\n\r\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

// (RFC 9112 §2.2) MAY support LF as line terminator.
TEST(RequestTest, SupportsNL) {
    MockSocketReader in("GET / HTTP/1.0\n\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

// (RFC 9112 §2.2) MUST return 400 if bare CR.
TEST(RequestTest, ThrowsOnJustCR) {
    MockSocketReader in("GET / HTTP/1.0\r\r");
    ASSERT_THROW(wait(Request::read(in)), BadRequest);
}

TEST(RequestTest, DetectsPersistentConnections) {
    {
        MockSocketReader in("GET / HTTP/1.0\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        ASSERT_FALSE(request->persistent());
    }
    {
        MockSocketReader in(
            "GET / HTTP/1.0\r\n"
            "Connection: keep-alive\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        ASSERT_TRUE(request->persistent());
    }
    {
        MockSocketReader in("GET / HTTP/1.1\r\nHost:h\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        ASSERT_TRUE(request->persistent());
    }
    {
        MockSocketReader in(
            "GET / HTTP/1.1\r\n"
            "Host: h\r\n"
            "Connection: close\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        ASSERT_FALSE(request->persistent());
    }
}

/* TESTS FOR START LINE */

TEST(RequestTest, FailsOnInvalidStartLine) {
    MockSocketReader in("bob");
    ASSERT_THROW(wait(Request::read(in)), BadRequest);
}

// (RFC 9112 §2.2) SHOULD ignore at least one leading CRLF.
TEST(RequestTest, IgnoresCRLFBeforeStart) {
    MockSocketReader in("\r\nGET / HTTP/1.0\r\n\r\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

TEST(RequestTest, ParsesMethod) {
    {
        MockSocketReader in("GET / HTTP/1.0\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        EXPECT_EQ(request->method, RequestMethod::Get);
    }
    {
        MockSocketReader in("HEAD / HTTP/1.0\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        EXPECT_EQ(request->method, RequestMethod::Head);
    }
    {
        MockSocketReader in("OPTIONS * HTTP/1.0\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        EXPECT_EQ(request->method, RequestMethod::Options);
    }
}

TEST(RequestTest, WhenInvalidMethod) {
    MockSocketReader in("PUT / HTTP/1.0\r\n\r\n");
    ASSERT_THROW(wait(Request::read(in)), MethodNotSupported);
}

TEST(RequestTest, ParsesTarget) {
    MockSocketReader in("GET /?search=q HTTP/1.0\r\n\r\n");
    auto request = wait(Request::read(in));
    ASSERT_TRUE(request.has_value());
    EXPECT_EQ(request->target.path(), "/");
    EXPECT_EQ(request->target.query("search"), "q");
}

TEST(RequestTest, WhenTargetHasBadChars) {
    MockSocketReader in("GET /\\ HTTP/1.0\r\n\r\n");
    ASSERT_THROW(wait(Request::read(in)), BadRequest);
}

TEST(RequestTest, WhenTargetLacksSlashPrefix) {
    MockSocketReader in("GET bob HTTP/1.0\r\n\r\n");
    ASSERT_THROW(wait(Request::read(in)), BadRequest);
}

TEST(RequestTest, WhenWildcardTarget) {
    {
        MockSocketReader in("GET * HTTP/1.0\r\n\r\n");
        ASSERT_THROW(wait(Request::read(in)), BadRequest);
    }
    {
        MockSocketReader in("OPTIONS * HTTP/1.0\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        ASSERT_EQ(request->target.raw(), "*");
    }
}

TEST(RequestTest, FailsOnTargetTooLong) {
    std::string target(Request::max_target_size + 1, 'a');
    MockSocketReader in(std::format("GET {} HTTP/1.0\r\n\r\n", target));
    ASSERT_THROW(wait(Request::read(in)), TargetTooLong);
}

TEST(RequestTest, ParsesProtocol) {
    {
        MockSocketReader in("GET / HTTP/1.0\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        EXPECT_EQ(request->protocol, Protocol::HTTP_1_0);
    }
    {
        MockSocketReader in("GET / HTTP/1.1\r\nHost:h\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        EXPECT_EQ(request->protocol, Protocol::HTTP_1_1);
    }
}

TEST(RequestTest, FailsOnUnsupportedProtocol) {
    MockSocketReader http09("GET /");
    EXPECT_THROW(wait(Request::read(http09)), UnsupportedProtocol);

    MockSocketReader http20("GET / HTTP/2.0");
    EXPECT_THROW(wait(Request::read(http20)), UnsupportedProtocol);
}

/* TESTS FOR HEADERS */

TEST(RequestTest, ParsesHeaders) {
    MockSocketReader in(
        "GET / HTTP/1.0\r\n"
        "Accept-Language: en    \r\n"
        "\r\n");

    auto request = wait(Request::read(in));
    ASSERT_TRUE(request.has_value());
    auto language = request->headers.accept_language;
    EXPECT_EQ(language.values().size(), 1);
    EXPECT_EQ(language.values()[0].locale, "en");
}

TEST(RequestTest, FailsWhenTooManyHeaders) {
    std::ostringstream ss;
    ss << "GET / HTTP/1.0\r\n";
    for (int i = 0; i != Request::max_header_count + 1; ++i)
        ss << "Header: value\r\n";
    ss << "\r\n";
    MockSocketReader in(ss.str());
    ASSERT_THROW(wait(Request::read(in)), HeadersTooNumerous);
}

TEST(RequestTest, FailsWhenContentLengthAndTransferEncodingSet) {
    MockSocketReader in(
        "GET / HTTP/1.0\r\n"
        "Content-Length: 0\r\n"
        "Transfer-Encoding: chunked\r\n"
        "\r\n0\r\n\r\n");
    EXPECT_THROW(wait(Request::read(in)), BadRequest);
}

TEST(RequestTest, IgnoresCaseInHeaderNames) {
    MockSocketReader in(
        "GET / HTTP/1.0\r\n"
        "ACCEPT-LANGUAGE: en    \r\n"
        "\r\n");

    auto request = wait(Request::read(in));
    ASSERT_TRUE(request.has_value());
    auto language = request->headers.accept_language;
    EXPECT_EQ(language.values().size(), 1);
    EXPECT_EQ(language.values()[0].locale, "en");
}

TEST(RequestTest, TrimsSpacesAroundHeaderValues) {
    {
        // field-name ":" field-value
        MockSocketReader in("GET / HTTP/1.0\r\nAccept-Language:en\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        auto language = request->headers.accept_language;
        EXPECT_EQ(language.values().size(), 1);
        EXPECT_EQ(language.values()[0].locale, "en");
    }
    {
        // field-name ":" SP field-value
        MockSocketReader in("GET / HTTP/1.0\r\nAccept-Language: en\r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        auto language = request->headers.accept_language;
        EXPECT_EQ(language.values().size(), 1);
        EXPECT_EQ(language.values()[0].locale, "en");
    }
    {
        // field-name ":" field-value SP
        MockSocketReader in("GET / HTTP/1.0\r\nAccept-Language:en \r\n\r\n");
        auto request = wait(Request::read(in));
        ASSERT_TRUE(request.has_value());
        auto language = request->headers.accept_language;
        EXPECT_EQ(language.values().size(), 1);
        EXPECT_EQ(language.values()[0].locale, "en");
    }
}

TEST(RequestTest, IgnoresUnknownHeader) {
    MockSocketReader in("GET / HTTP/1.0\r\nHost:a\r\n\r\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

// (RFC 9110 §5.2) Duplicate fields are combined with comma separation.
// (RFC 9110 §5.3) ... except for cookies and values that can't be lists.
//
// Deciding which values can't be lists, i.e. field-specific syntax, is out
// of scope of the request parser. It will just join everything per §5.2.
TEST(RequestTest, CombinesDuplicatedHeaders) {
    MockSocketReader in(
        "GET / HTTP/1.0\r\n"
        "Accept-Language: en\r\n"
        "Accept-Language: fr\r\n"
        "\r\n");
    auto request = wait(Request::read(in));
    ASSERT_TRUE(request.has_value());
    auto language = request->headers.accept_language;
    EXPECT_THAT(language.values(), testing::UnorderedElementsAre(
        headers::AcceptLanguageHeader::Value {.locale = "en"},
        headers::AcceptLanguageHeader::Value {.locale = "fr"}
    ));
}

/* TESTS FOR BODY */

TEST(RequestTest, ParsesEmptyBody) {
    // (RFC 9112 §6.3) Various ways to determine message body length.
    {
        MockSocketReader in(
            "GET / HTTP/1.0\r\n"
            "Content-Length: 0\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }
    {
        MockSocketReader in(
            "GET / HTTP/1.0\r\n"
            "Content-Length: 0,0, 0\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }

    // (RFC 9112 §7.1) MUST be able to parse chunked transfer coding.
    {
        MockSocketReader in(
            "GET / HTTP/1.0\r\n"
            "Transfer-Encoding: chunked\r\n"
            "\r\n"
            "0\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }
    {
        MockSocketReader in(
            "GET / HTTP/1.0\r\n"
            "Transfer-Encoding: chunked\r\n"
            "\r\n"
            "0;extension=value\r\n"
            "Trailer: value\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }
}

TEST(RequestTest, FailsOnContent) {
    MockSocketReader in(
        "GET / HTTP/1.0\r\n"
        "Content-Length: 5\r\n"
        "\r\n"
        "Hello");
    EXPECT_THROW(wait(Request::read(in)), ContentTooLong);
}
