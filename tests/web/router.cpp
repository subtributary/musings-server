#include "../../src/web/router.h"

#include <gtest/gtest.h>

using namespace musings::http;
using namespace musings::web;

namespace {
    struct HandleRequest : Route {
    protected:
        bool handle_get(Response& response, const Request& request) override {
            response.ok("handled", "example/example");
            return true;
        }
        bool handle_head(Response& response, const Request& request) override {
            response.ok("", "example/example");
            return true;
        }
        bool handle_options(Response& response, const Request& request) override {
            response.options();
            return true;
        }
    };

    struct IgnoreRequest : Route {
    protected:
        bool handle_get(Response& response, const Request& request) override {
            return false;
        }
        bool handle_head(Response& response, const Request& request) override {
            return false;
        }
        bool handle_options(Response& response, const Request& request) override {
            return false;
        }
    };
}

TEST(RouterTest, NoRoutes) {
    Router router;
    Request request;
    request.method = RequestMethod::Get;

    Response response;
    router.handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::NotFound);
}

TEST(RouterTest, WhenRouteHandlesRequest) {
    Router router;
    router.add<HandleRequest>();
    Request request;
    request.method = RequestMethod::Get;

    Response response;
    router.handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_EQ(response.body, "handled");
}

TEST(RouterTest, WhenRouteIgnoresRequest) {
    Router router;
    router.add<IgnoreRequest>();
    Request request;
    request.method = RequestMethod::Get;

    Response response;
    router.handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::NotFound);
}
