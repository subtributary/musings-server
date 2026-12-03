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
            response.body = "test";
            response.headers.content_length = response.body.length();
        }
    };
    struct MockMovedMiddleware : Middleware {
        void handle(Response& response, const Request& request) override {
            response.code = ResponseCode::MovedPermanently;
            response.body = "moved to elsewhere";
            response.headers.content_length = response.body.length();
            response.headers.location = "/new-location";
        }
    };
    struct MockNotFoundMiddleware : Middleware {
        void handle(Response& response, const Request& request) override {
            response.code = ResponseCode::NotFound;
            response.body = "not found";
            response.headers.content_length = response.body.length();
        }
    };
}

TEST(OptionsTest, WhenNotOptionsRequest) {
    Request request;
    request.method = RequestMethod::Get;
    auto uri = Uri::parse("/");

    Server server{"::1", 0};
    server.use<Options>();
    server.use<MockOkMiddleware>();
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_TRUE(response.headers.allow.empty());
    EXPECT_EQ(response.headers.content_length.value(), 4);
    EXPECT_FALSE(response.body.empty());
}

TEST(OptionsTest, WhenWildcardTarget) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = Uri("*");

    Server server{"::1", 0};
    server.use<Options>();
    server.use<MockNotFoundMiddleware>();
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_THAT(response.headers.allow.values(), testing::ElementsAre(
        AllowHeader::Get,
        AllowHeader::Head,
        AllowHeader::Options));
    EXPECT_TRUE(response.headers.content_length.empty());
    EXPECT_TRUE(response.body.empty());
}

TEST(OptionsTest, WhenRouteTarget) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = Uri("/");

    Server server{"::1", 0};
    server.use<Options>();
    server.use<MockOkMiddleware>();
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_THAT(response.headers.allow.values(), testing::ElementsAre(
        AllowHeader::Get,
        AllowHeader::Head,
        AllowHeader::Options));
    EXPECT_TRUE(response.headers.content_length.empty());
    EXPECT_TRUE(response.body.empty());
}

TEST(OptionsTest, WhenRedirectResponse) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = Uri("/PATH");

    Server server{"::1", 0};
    server.use<Options>();
    server.use<MockMovedMiddleware>();
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_TRUE(response.headers.allow.empty());
    EXPECT_FALSE(response.headers.location.empty());
    EXPECT_FALSE(response.body.empty());
}

TEST(OptionsTest, WhenErrorResponse) {
    Request request;
    request.method = RequestMethod::Options;
    request.target = Uri("/PATH");

    Server server{"::1", 0};
    server.use<Options>();
    server.use<MockNotFoundMiddleware>();
    Response response = server.handle(request);

    EXPECT_EQ(response.code, ResponseCode::NotFound);
    EXPECT_TRUE(response.headers.allow.empty());
    EXPECT_FALSE(response.body.empty());
}
