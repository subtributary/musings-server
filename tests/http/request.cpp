#include "../../src/http/request.h"
#include <gtest/gtest.h>
#include "mocks.h"
#include "../../src/http/exception.h"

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
    MockSocket in("GET / HTTP/1.0\r\n\r\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

// (RFC 9112 §2.2) MAY support LF as line terminator.
TEST(RequestTest, SupportsNL) {
    MockSocket in("GET / HTTP/1.0\n\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

// (RFC 9112 §2.2) MUST return 400 if bare CR.
TEST(RequestTest, ThrowsOnJustCR) {
    MockSocket in("GET / HTTP/1.0\r\r");
    ASSERT_THROW(wait(Request::read(in)), BadRequest);
}

/* TESTS FOR START LINE */

TEST(RequestTest, FailsOnInvalidStartLine) {
    MockSocket in("bob");
    ASSERT_THROW(wait(Request::read(in)), BadRequest);
}

// (RFC 9112 §2.2) SHOULD ignore at least one leading CRLF.
TEST(RequestTest, IgnoresCRLFBeforeStart) {
    MockSocket in("\r\nGET / HTTP/1.0\r\n\r\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

TEST(RequestTest, ParsesMethod) {
    {
        MockSocket in("GET / HTTP/1.0\r\n\r\n");
        Request request = wait(Request::read(in));
        EXPECT_EQ(request.method(), Method::GET);
    }
    {
        MockSocket in("HEAD / HTTP/1.0\r\n\r\n");
        Request request = wait(Request::read(in));
        EXPECT_EQ(request.method(), Method::HEAD);
    }
}

TEST(RequestTest, FailsOnInvalidMethod) {
    MockSocket in("PUT / HTTP/1.0\r\n\r\n");
    ASSERT_THROW(wait(Request::read(in)), MethodNotSupported);
}

TEST(RequestTest, ParsesTarget) {
    MockSocket in("GET /path HTTP/1.0\r\n\r\n");
    Request request = wait(Request::read(in));
    EXPECT_EQ(request.target(), "/path");
}

TEST(RequestTest, FailsOnTargetTooLong) {
    std::string target(Request::max_target_size + 1, 'a');
    MockSocket in(std::format("GET {} HTTP/1.0\r\n\r\n", target));
    ASSERT_THROW(wait(Request::read(in)), TargetTooLong);
}

TEST(RequestTest, ParsesProtocol) {
    {
        MockSocket in("GET / HTTP/1.0\r\n\r\n");
        Request request = wait(Request::read(in));
        EXPECT_EQ(request.protocol(), Protocol::HTTP_1_0);
    }
    {
        // The Host header is required for HTTP/1.1.
        MockSocket in("GET / HTTP/1.1\r\nHost:a\r\n\r\n");
        Request request = wait(Request::read(in));
        EXPECT_EQ(request.protocol(), Protocol::HTTP_1_1);
    }
}

TEST(RequestTest, FailsOnUnsupportedProtocol) {
    MockSocket http09("GET /");
    EXPECT_THROW(wait(Request::read(http09)), UnsupportedProtocol);

    MockSocket http20("GET / HTTP/2.0");
    EXPECT_THROW(wait(Request::read(http20)), UnsupportedProtocol);
}

/* TESTS FOR HEADERS */

TEST(RequestTest, ParsesHeaders) {
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "Accept: */*            \r\n"
        "Accept-Language: en    \r\n"
        "Connection: close      \r\n"
        "\r\n");

    Request request = wait(Request::read(in));
    EXPECT_EQ(request.header(RequestHeader::Accept), "*/*");
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "en");
    EXPECT_EQ(request.header(RequestHeader::Connection), "close");
}

TEST(RequestTest, FailsWhenNoHeadersTerminator) {
    {
        MockSocket in("GET / HTTP/1.0");
        EXPECT_THROW(wait(Request::read(in)), std::runtime_error);
    }
    {
        MockSocket in("GET / HTTP/1.0\r\n");
        EXPECT_THROW(wait(Request::read(in)), std::runtime_error);
    }
    {
        MockSocket in("GET / HTTP/1.0\r\nAccept:*/*");
        EXPECT_THROW(wait(Request::read(in)), std::runtime_error);
    }
    {
        MockSocket in("GET / HTTP/1.0\r\nAccept:*/*\r\n");
        EXPECT_THROW(wait(Request::read(in)), std::runtime_error);
    }
}

TEST(RequestTest, FailsWhenTooManyHeaders) {
    std::ostringstream ss;
    ss << "GET / HTTP/1.0\r\n";
    for (int i = 0; i != Request::max_header_count + 1; ++i)
        ss << "Header: value\r\n";
    ss << "\r\n";
    MockSocket in(ss.str());
    ASSERT_THROW(wait(Request::read(in)), HeadersTooNumerous);
}

TEST(RequestTest, FailsWhenContentLengthAndTransferEncodingSet) {
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "Content-Length: 0\r\n"
        "Transfer-Encoding: chunked\r\n"
        "\r\n0\r\n\r\n");
    EXPECT_THROW(wait(Request::read(in)), BadRequest);
}

TEST(RequestTest, IgnoresCaseInHeaderNames) {
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "accept: */*            \r\n"
        "ACCEPT-LANGUAGE: en    \r\n"
        "\r\n");

    Request request = wait(Request::read(in));
    EXPECT_EQ(request.header(RequestHeader::Accept), "*/*");
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "en");
}

TEST(RequestTest, TrimsSpacesAroundHeaderValues) {
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "Accept:*/*\r\n"            // field-name ":" field-value
        "Accept-Language: en\r\n"   // field-name ":" SP field-value
        "Connection:close \r\n"     // field-name ":" field-value SP
        "\r\n");

    Request request = wait(Request::read(in));
    EXPECT_EQ(request.header(RequestHeader::Accept), "*/*");
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "en");
    EXPECT_EQ(request.header(RequestHeader::Connection), "close");
}

TEST(RequestTest, IncludesSpacesInHeaderValues) {
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "Accept-Language: fr-CH, fr, en \r\n"
        "\r\n");

    Request request = wait(Request::read(in));
    EXPECT_EQ(request.header(RequestHeader::AcceptLanguage), "fr-CH, fr, en");
}

TEST(RequestTest, IgnoresUnknownHeader) {
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "Host:a\r\n"
        "\r\n");
    ASSERT_NO_THROW(wait(Request::read(in)));
}

// (RFC 9110 §5.2) Duplicate fields are combined with comma separation.
// (RFC 9110 §5.3) ... except for cookies and values that can't be lists.
//
// Deciding which values can't be lists, i.e. field-specific syntax, is out
// of scope of the request parser. It will just join everything per §5.2.
TEST(RequestTest, CombinesDuplicatedHeaders) {
    {
        MockSocket in(
            "GET / HTTP/1.0\r\n"
            "Content-Length: 0      \r\n"
            "Content-Length: 0      \r\n"
            "\r\n");
        Request request = wait(Request::read(in));
        EXPECT_EQ(request.header(RequestHeader::ContentLength), "0, 0");
    }
}

/* TESTS FOR BODY */

TEST(RequestTest, ParsesEmptyBody) {
    // (RFC 9112 §6.3) Various ways to determine message body length.
    {
        MockSocket in(
            "GET / HTTP/1.0\r\n"
            "Content-Length: 0\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }
    {
        MockSocket in(
            "GET / HTTP/1.0\r\n"
            "Content-Length: 0,0, 0\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }

    // (RFC 9112 §7.1) MUST be able to parse chunked transfer coding.
    {
        MockSocket in(
            "GET / HTTP/1.0\r\n"
            "Transfer-Encoding: chunked\r\n"
            "\r\n"
            "0\r\n"
            "\r\n");
        EXPECT_NO_THROW(wait(Request::read(in)));
    }
    {
        MockSocket in(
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
    MockSocket in(
        "GET / HTTP/1.0\r\n"
        "Content-Length: 5\r\n"
        "\r\n"
        "Hello");
    EXPECT_THROW(wait(Request::read(in)), ContentTooLong);
}
