#include "../../src/http/request.h"
#include "../../src/http/exception.h"

#include <gtest/gtest.h>

using namespace musings::http;

/*
 * The tests herein are organized by the part of the HTTP message being tested.
 *
 *  0. Whole / general
 *  1. Start line (method target protocol)
 *  2. Headers
 *  3. Body
 */

TEST(RequestTest, SupportsCRNL) {
    std::istringstream in("GET / HTTP/1.0\r\n\r\n");
    ASSERT_NO_THROW(Request{in});
}

TEST(RequestTest, SupportsNL) {
    std::istringstream in("GET / HTTP/1.0\n\n");
    ASSERT_NO_THROW(Request{in});
}

/* TESTS FOR START LINE */

TEST(RequestTest, FailsOnInvalidStartLine) {
    std::istringstream in("bob");
    ASSERT_THROW(Request{in}, BadRequest);
}

TEST(RequestTest, ParsesMethod) {
    Request request;
    {
        std::istringstream in("GET / HTTP/1.0\r\n\r\n");
        ASSERT_NO_THROW(request = Request(in));
        EXPECT_EQ(request.method(), Method::GET);
    }
    {
        std::istringstream in("HEAD / HTTP/1.0\r\n\r\n");
        ASSERT_NO_THROW(request = Request(in));
        EXPECT_EQ(request.method(), Method::HEAD);
    }
}

TEST(RequestTest, FailsOnInvalidMethod) {
    std::istringstream in("PUT / HTTP/1.0\r\n\r\n");
    ASSERT_THROW(Request{in}, MethodNotSupported);
}

TEST(RequestTest, ParsesTarget) {
    Request request;
    std::istringstream in("GET /path HTTP/1.0\r\n\r\n");
    ASSERT_NO_THROW(request = Request(in));
    EXPECT_EQ(request.target(), "/path");
}

TEST(RequestTest, FailsOnTargetTooLong) {
    std::string target(Request::max_target_size + 1, 'a');
    std::istringstream in(std::format("GET {} HTTP/1.0\r\n\r\n", target));
    ASSERT_THROW(Request{in}, TargetTooLong);
}

TEST(RequestTest, ParsesProtocol) {
    Request request;
    {
        std::istringstream in("GET / HTTP/1.0\r\n\r\n");
        ASSERT_NO_THROW(request = Request(in));
        EXPECT_EQ(request.protocol(), Protocol::HTTP_1_0);
    }
    {
        // The Host header is required for HTTP/1.1.
        std::istringstream in("GET / HTTP/1.1\r\nHost:a\r\n\r\n");
        ASSERT_NO_THROW(request = Request(in));
        EXPECT_EQ(request.protocol(), Protocol::HTTP_1_1);
    }
}

TEST(RequestTest, FailsOnUnsupportedProtocol) {
    std::istringstream http09("GET /");
    EXPECT_THROW(Request{http09}, UnsupportedProtocol);

    std::istringstream http20("GET / HTTP/2.0");
    EXPECT_THROW(Request{http20}, UnsupportedProtocol);
}

/* TESTS FOR HEADERS */

TEST(RequestTest, ParsesHeaders) {
    // Test every header that we process.
    std::istringstream in(
        "GET / HTTP/1.0\r\n"
        "Accept: */*            \r\n"
        "Accept-Language: en    \r\n"
        "Connection: close      \r\n"
        "Content-Length: 0      \r\n"
        "\r\n");

    Request request;
    ASSERT_NO_THROW(request = Request(in));
    EXPECT_EQ(request.header(RequestHeader::Accept), "*/*");
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "en");
    EXPECT_EQ(request.header(RequestHeader::Connection), "close");
}

TEST(RequestTest, FailsWithoutHeadersTerminator) {
    {
        std::istringstream in("GET / HTTP/1.0");
        ASSERT_THROW(Request{in}, BadRequest);
    }
    {
        std::istringstream in("GET / HTTP/1.0\r\n");
        ASSERT_THROW(Request{in}, BadRequest);
    }
    {
        std::istringstream in("GET / HTTP/1.0\r\nAccept:*/*");
        ASSERT_THROW(Request{in}, BadRequest);
    }
    {
        std::istringstream in("GET / HTTP/1.0\r\nAccept:*/*\r\n");
        ASSERT_THROW(Request{in}, BadRequest);
    }
}

TEST(RequestTest, IgnoresCaseInHeaderNames) {
    std::istringstream in(
        "GET / HTTP/1.0\r\n"
        "accept: */*            \r\n"
        "ACCEPT-LANGUAGE: en    \r\n"
        "\r\n");

    Request request;
    ASSERT_NO_THROW(request = Request(in));
    EXPECT_EQ(request.header(RequestHeader::Accept), "*/*");
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "en");
}

TEST(RequestTest, TrimsSpacesAroundHeaderValues) {
    std::istringstream in(
        "GET / HTTP/1.0\r\n"
        "Accept:*/*\r\n"            // field-name ":" field-value
        "Accept-Language: en\r\n"   // field-name ":" SP field-value
        "Connection:close \r\n"     // field-name ":" field-value SP
        "\r\n");

    Request request;
    ASSERT_NO_THROW(request = Request(in));
    EXPECT_EQ(request.header(RequestHeader::Accept), "*/*");
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "en");
    EXPECT_EQ(request.header(RequestHeader::Connection), "close");
}

TEST(RequestTest, IncludesSpacesInHeaderValues) {
    std::istringstream in(
        "GET / HTTP/1.0\r\n"
        "Accept-Language: fr-CH, fr, en \r\n"
        "\r\n");

    Request request;
    ASSERT_NO_THROW(request = Request(in));
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "fr-CH, fr, en");

}

TEST(RequestTest, IgnoresUnknownHeader) {
    std::istringstream in(
        "GET / HTTP/1.0\r\n"
        "Host:a\r\n"
        "\r\n");
    ASSERT_NO_THROW(Request{in});
}

TEST(RequestTest, FailsOnDuplicateHeader) {
    // Test every header that we process.
    {
        std::istringstream in(
            "GET / HTTP/1.0\r\n"
            "Accept: text/plain     \r\n"
            "Accept: */*            \r\n"
            "\r\n");
        EXPECT_THROW(Request{in}, BadRequest);
    }
    {
        std::istringstream in(
            "GET / HTTP/1.0\r\n"
            "Accept-Language: en-US \r\n"
            "Accept-Language: en    \r\n"
            "\r\n");
        EXPECT_THROW(Request{in}, BadRequest);
    }
    {
        std::istringstream in(
            "GET / HTTP/1.0\r\n"
            "Connection: close      \r\n"
            "Connection: keep-alive \r\n"
            "\r\n");
        EXPECT_THROW(Request{in}, BadRequest);
    }
    {
        std::istringstream in(
            "GET / HTTP/1.0\r\n"
            "Content-Length: 0      \r\n"
            "Content-Length: 0      \r\n"
            "\r\n");
        EXPECT_THROW(Request{in}, BadRequest);
    }
}

/* TESTS FOR BODY */

TEST(RequestTest, FailsOnBody) {
    std::istringstream in(
        "GET / HTTP/1.0\r\n"
        "Content-Length: 5\r\n"
        "\r\n"
        "Hello");
    EXPECT_THROW(Request{in}, BodyTooLong);
}

