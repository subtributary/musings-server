#include "../../../src/http/middleware/head.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http;
using namespace musings::http::middleware;

TEST(HeadTest, WhenNotHeadRequest) {
    Request request;
    Response response;
    response.body = "test";
    response.headers.content_length = 4;

    Head middleware;
    middleware.handle(response, request);

    EXPECT_EQ(response.headers.content_length.value(), 4);
    EXPECT_FALSE(response.body.empty());
}

TEST(HeadTest, WhenHeadRequest) {
    Request request;
    request.method = RequestMethod::Head;
    Response response;
    response.body = "test";
    response.headers.content_length = 4;

    Head middleware;
    middleware.handle(response, request);

    EXPECT_EQ(response.headers.content_length.value(), 4);
    EXPECT_TRUE(response.body.empty());
}
