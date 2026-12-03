#include "../../src/web/router.h"

#include <gtest/gtest.h>

using namespace musings::http;
using namespace musings::web;

namespace {
    struct HandleRequest : Route {
        bool handle(Response& response, const Request& request) override {
            response.body = "handled";
            return true;
        }
    };

    struct IgnoreRequest : Route {
        bool handle(Response& response, const Request& request) override {
            return false;
        }
    };
}

TEST(RouterTest, NoRoutes) {
    Router router;

    Request request;
    Response response;
    router.handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::NotFound);
}

TEST(RouterTest, WhenRouteHandlesRequest) {
    Router router;
    router.add<HandleRequest>();

    Request request;
    Response response;
    router.handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_EQ(response.body, "handled");
}

TEST(RouterTest, WhenRouteIgnoresRequest) {
    Router router;
    router.add<IgnoreRequest>();

    Request request;
    Response response;
    router.handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::NotFound);
}
