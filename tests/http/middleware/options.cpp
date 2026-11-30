#include "../../../src/http/middleware/options.h"
#include "../../../src/http/server.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http;
using namespace musings::http::headers;
using namespace musings::http::middleware;

namespace {
    struct MockOkMiddleware : Middleware {
        void handle(Response& response, const Request& request) override {
            response.code = ResponseCode::Ok;
            response.headers.content_length = response.body.length();
            response.body = "test";
        }
    };
    struct MockMovedMiddleware : Middleware {
        void handle(Response& response, const Request& request) override {
            response.code = ResponseCode::MovedPermanently;
            response.headers.content_length = response.body.length();
            response.headers.location = "/new-location";
            response.body = "moved to elsewhere";
        }
    };
    struct MockNotFoundMiddleware : Middleware {
        void handle(Response& response, const Request& request) override {
            response.code = ResponseCode::NotFound;
            response.headers.content_length = response.body.length();
            response.body = "not found";
        }
    };
}

TEST(HeadTests, WhenNotOptionsRequest) {
    Request request;
    request.method = RequestMethod::Get;
    request.target = "/";

    Server server{"::1", 0};
    Options middleware; server.use(&middleware);
    MockOkMiddleware mock; server.use(&mock);
    Response response = server.handle(request);

    EXPECT_TRUE(response.headers.allow.empty());
    EXPECT_EQ(response.headers.content_length.value(), 4);
    EXPECT_FALSE(response.body.empty());
}

TEST(HeadTests, WhenWildcardTarget) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = "*";

    Server server{"::1", 0};
    Options middleware; server.use(&middleware);
    MockOkMiddleware mock; server.use(&mock);
    Response response = server.handle(request);

    EXPECT_THAT(response.headers.allow.values(), testing::ElementsAre(
        AllowHeader::Get,
        AllowHeader::Head,
        AllowHeader::Options));
    EXPECT_TRUE(response.headers.content_length.empty());
    EXPECT_TRUE(response.body.empty());
}

TEST(HeadTests, WhenRouteTarget) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = "/";

    Server server{"::1", 0};
    Options middleware; server.use(&middleware);
    MockOkMiddleware mock; server.use(&mock);
    Response response = server.handle(request);

    EXPECT_THAT(response.headers.allow.values(), testing::ElementsAre(
        AllowHeader::Get,
        AllowHeader::Head,
        AllowHeader::Options));
    EXPECT_TRUE(response.headers.content_length.empty());
    EXPECT_TRUE(response.body.empty());
}

TEST(HeadTests, WhenRedirectResponse) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = "/PATH";

    Server server{"::1", 0};
    Options middleware; server.use(&middleware);
    MockMovedMiddleware mock; server.use(&mock);
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_TRUE(response.headers.allow.empty());
    EXPECT_FALSE(response.headers.location.empty());
}

TEST(HeadTests, WhenErrorResponse) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = "/PATH";

    Server server{"::1", 0};
    Options middleware; server.use(&middleware);
    MockNotFoundMiddleware mock; server.use(&mock);
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_TRUE(response.headers.allow.empty());
    EXPECT_FALSE(response.headers.location.empty());
}
