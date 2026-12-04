#include "../../../src/http/middleware/normal-paths.h"

#include <gtest/gtest.h>

using namespace musings::http;
using namespace musings::http::middleware;

TEST(NormalPaths, GoodFilePath) {
    Request request;
    request.target = Uri("/file");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
}

TEST(NormalPaths, GoodDirPath) {
    Request request;
    request.target = Uri("/dir/");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::Ok);
}

TEST(NormalPaths, EmptyTarget) {
    Request request;
    request.target = Uri("");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/");
}

TEST(NormalPaths, EmptyPathWithQuery) {
    Request request;
    request.target = Uri("?q=1");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/?q=1");
}

TEST(NormalPaths, NoLeadingSlash) {
    Request request;
    request.target = Uri("path");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/path");
}

TEST(NormalPaths, HasDotSegment) {
    Request request;
    request.target = Uri("/path/./file");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/path/file");
}

TEST(NormalPaths, HasDotDotSegment) {
    Request request;
    request.target = Uri("/path/../file");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/file");
}

TEST(NormalPaths, HasEmptySegment) {
    Request request;
    request.target = Uri("/path//file");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/path/file");
}

TEST(NormalPaths, TraversesAboveRoot) {
    Request request;
    request.target = Uri("/../file");

    Response response;
    NormalPaths().handle(response, request);

    EXPECT_EQ(response.code, ResponseCode::MovedPermanently);
    EXPECT_EQ(response.headers.location, "/file");
}
