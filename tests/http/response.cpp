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
 *  4. helper functions
 */

/* TESTS FOR START LINE */

TEST(ResponseTest, WritesCorrectProtocol) {
    {
        Response response;
        response.protocol = Protocol::HTTP_1_0;
        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 200 OK\r\n\r\n");
    }
    {
        Response response;
        response.protocol = Protocol::HTTP_1_1;
        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.1 200 OK\r\n\r\n");
    }
}

TEST(ResponseTest, WritesCorrectCodePhrase) {
    // Test every response code that we support.
    {
        Response response;
        response.code = ResponseCode::Ok;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 200 OK\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::MovedPermanently;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 301 Moved Permanently\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::BadRequest;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 400 Bad Request\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::NotFound;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 404 Not Found\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::MethodNotAllowed;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 405 Method Not Allowed\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::ContentTooLarge;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 413 Content Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::URITooLarge;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 414 URI Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::UnsupportedMediaType;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 415 Unsupported Media Type\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::RequestHeaderFieldsTooLarge;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(),
            "HTTP/1.0 431 Request Header Fields Too Large\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::InternalServerError;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 500 Internal Server Error\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::NotImplemented;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(), "HTTP/1.0 501 Not Implemented\r\n\r\n");
    }
    {
        Response response;
        response.code = ResponseCode::HTTPVersionNotSupported;

        MockSocketWriter out;
        wait(response.write(out));
        ASSERT_EQ(out.data(),
            "HTTP/1.0 505 HTTP Version Not Supported\r\n\r\n");
    }
}

/* TESTS FOR HEADERS */

TEST(ResponseTest, SendsHeaders) {
    Response response;
    response.headers.allow.add(headers::AllowHeader::Get);
    response.headers.connection = headers::ConnectionHeader::Close;
    response.headers.content_disposition = headers::ContentDisposition::Inline;
    response.headers.content_length = 5;
    response.headers.content_type = "text/plain";
    response.headers.location = "/";

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "Allow: GET\r\n"
        "Connection: close\r\n"
        "Content-Disposition: inline\r\n"
        "Content-Length: 5\r\n"
        "Content-Type: text/plain\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "Location: /\r\n"
        "\r\n");
}

TEST(ResponseTest, ClearedHeadersNotSent) {
    Response response;
    response.headers.allow.add(headers::AllowHeader::Get);
    response.headers.connection = headers::ConnectionHeader::Close;
    response.headers.content_disposition = headers::ContentDisposition::Inline;
    response.headers.content_length = 5;
    response.headers.content_type = "text/plain";
    response.headers.location = "/";

    response.headers.allow.clear();
    response.headers.connection.clear();
    response.headers.content_disposition.clear();
    response.headers.content_length.clear();
    response.headers.content_type.clear();
    response.headers.location.clear();

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(), "HTTP/1.0 200 OK\r\n\r\n");
}

/* TESTS FOR BODY */

TEST(ResponseTest, SendBody) {
    Response response;
    response.body = "hello";

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "\r\n"
        "hello");
}

/* TESTS FOR HELPER FUNCTIONS */

TEST(ResponseTest, BadRequest) {
    Response response;
    response.bad_request("message");

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 400 Bad Request\r\n"
        "Content-Length: 7\r\n"
        "Content-Type: text/plain\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "\r\n"
        "message");
}

TEST(ResponseTest, OkWithAttachment) {
    Response response;
    response.ok("binary", "application/octet-stream");

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "Content-Disposition: attachment\r\n"
        "Content-Length: 6\r\n"
        "Content-Type: application/octet-stream\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "\r\n"
        "binary");
}

TEST(ResponseTest, OkWithHtml) {
    Response response;
    response.ok("<!doctype html><title>x</title>", "text/html");

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "Content-Length: 31\r\n"
        "Content-Type: text/html\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "\r\n"
        "<!doctype html><title>x</title>");
}

TEST(ResponseTest, Options) {
    Response response;
    response.options();

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 200 OK\r\n"
        "Allow: GET, HEAD, OPTIONS\r\n"
        "\r\n");
}

TEST(ResponseTest, Redirect) {
    Response response;
    response.redirect("target");

    MockSocketWriter out;
    wait(response.write(out));

    ASSERT_EQ(out.data(),
        "HTTP/1.0 301 Moved Permanently\r\n"
        "Content-Length: 6\r\n"
        "Content-Type: text/plain\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "Location: target\r\n"
        "\r\n"
        "target");
}
