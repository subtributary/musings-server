#include "../../src/http/response.h"
#include <ranges>
#include <gtest/gtest.h>
#include "mocks.h"

using namespace musings::http;

/*
 * The tests herein are organized by the part of the HTTP message being tested.
 *
 *  1. Start line (protocol status-code reason-phrase)
 *  2. headers
 *  3. body
 *
 *  NOTE: Some messages in the tests are technically invalid. `Request` sends
 *  what it is given, and it is given simple parameters for the tests.
 */

/* TESTS FOR START LINE */

TEST(ResponseTest, UsesSameProtocolAsRequest) {
    {
        MockSocket socket("GET / HTTP/1.0\r\n\r\n");
        wait(Response(wait(Request::read(socket))).write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 200 OK\r\n\r\n");
    }
    {
        MockSocket socket("GET / HTTP/1.1\r\n\r\n");
        wait(Response(wait(Request::read(socket))).write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.1 200 OK\r\n\r\n");
    }
}

TEST(ResponseTest, UsesCorrectCodePhrase) {
    // Test every response code that we support.
    {
        Response response;
        response.code(Code::OK);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 200 OK\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::MovedPermanently);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 301 Moved Permanently\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::BadRequest);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 400 Bad Request\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::NotFound);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 404 Not Found\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::MethodNotAllowed);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 405 Method Not Allowed\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::ContentTooLarge);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 413 Content Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::URITooLarge);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 414 URI Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::UnsupportedMediaType);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(),
            "HTTP/1.0 415 Unsupported Media Type\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::RequestHeaderFieldsTooLarge);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(),
            "HTTP/1.0 431 Request Header Fields Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::InternalServerError);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 500 Internal Server Error\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::NotImplemented);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(), "HTTP/1.0 501 Not Implemented\r\n\r\n");
    }
    {
        Response response;
        response.code(Code::HTTPVersionNotSupported);

        MockSocket socket;
        wait(response.write(socket));
        ASSERT_EQ(socket.read(),
            "HTTP/1.0 505 HTTP Version Not Supported\r\n\r\n");
    }
}

/* TESTS FOR HEADERS */

TEST(ResponseTest, SendsHeaders) {
    Response response;
    response.header(ResponseHeader::Allow, "GET");
    response.header(ResponseHeader::Connection, "close");
    response.header(ResponseHeader::ContentType, "text/plain");
    response.header(ResponseHeader::Location, "/");

    MockSocket socket;
    wait(response.write(socket));

    ASSERT_EQ(socket.read(),
        "HTTP/1.0 200 OK\r\n"
        "Allow: GET\r\n"
        "Connection: close\r\n"
        "Content-Type: text/plain\r\n"
        "Location: /\r\n"
        "\r\n");
}

/* TESTS FOR BODY */

TEST(ResponseTest, SendBody) {
    Response response;
    response.body("hello");

    MockSocket socket;
    wait(response.write(socket));

    ASSERT_EQ(socket.read(), "HTTP/1.0 200 OK\r\n\r\nhello");
}
