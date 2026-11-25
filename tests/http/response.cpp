#include "../../src/http/response.h"
#include <ranges>
#include <gtest/gtest.h>
#include "wait.h"
#include "../../src/http/request.h"
#include "../../src/http/socket-writer.h"

using namespace musings::http;

namespace {
    class MockSocketWriter : public SocketWriter {
        std::stringstream stream_;
    public:
        std::string data() const { return stream_.str(); }

        asio::awaitable<void> write(std::string_view message) override {
            stream_ << message;
            co_return;
        }
    };
}

/*
 * These tests are organized by the part of the HTTP message being tested.
 *
 *  1. Start line (protocol status-code reason-phrase)
 *  2. headers
 *  3. body
 */

/* TESTS FOR START LINE */

TEST(ResponseTest, UsesSameProtocolAsRequest) {
    {
        Request request(Method::GET, "/", Protocol::HTTP_1_0);
        MockSocketWriter out;
        wait(Response::for_request(request).write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 200 OK\r\n\r\n");
    }
    {
        Request request(Method::GET, "/", Protocol::HTTP_1_1);
        MockSocketWriter out;
        wait(Response::for_request(request).write(out));
        ASSERT_EQ(out.data(), "HTTP/1.1 200 OK\r\n\r\n");
    }
}

TEST(ResponseTest, UsesCorrectCodePhrase) {
    // Test every response code that we support.
    {
        Response response;
        response.code = Code::OK;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 200 OK\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::MovedPermanently;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 301 Moved Permanently\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::BadRequest;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 400 Bad Request\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::NotFound;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 404 Not Found\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::MethodNotAllowed;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 405 Method Not Allowed\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::ContentTooLarge;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 413 Content Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::URITooLarge;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 414 URI Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::UnsupportedMediaType;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 415 Unsupported Media Type\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::RequestHeaderFieldsTooLarge;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(),
            "HTTP/1.0 431 Request Header Fields Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::InternalServerError;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 500 Internal Server Error\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::NotImplemented;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 501 Not Implemented\r\n\r\n");
    }
    {
        Response response;
        response.code = Code::HTTPVersionNotSupported;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(),
            "HTTP/1.0 505 HTTP Version Not Supported\r\n\r\n");
    }
}

/* TESTS FOR HEADERS */

TEST(ResponseTest, SendsHeaders) {
    Response response;
    response.headers.allow.enable();
    response.headers.connection = headers::ConnectionHeader::Close;
    response.headers.content_type = "text/plain";
    response.headers.location = "/";

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "Allow: GET, HEAD\r\n"
        "Connection: close\r\n"
        "Content-Type: text/plain\r\n"
        "Location: /\r\n"
        "\r\n");
}

TEST(ResponseTest, ClearedHeadersNotSent) {
    Response response;
    response.headers.allow.enable();
    response.headers.connection = headers::ConnectionHeader::Close;
    response.headers.content_type = "text/plain";
    response.headers.location = "/";

    response.headers.allow.clear();
    response.headers.connection.clear();
    response.headers.content_type.clear();
    response.headers.location.clear();

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(), "HTTP/1.0 200 OK\r\n\r\n");
}

/* TESTS FOR BODY */

TEST(ResponseTest, SendBody) {
    Response response;
    response.body("hello");

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "Content-Length: 5\r\n"
        "\r\n"
        "hello");
}
