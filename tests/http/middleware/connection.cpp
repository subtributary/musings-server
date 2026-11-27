#include "../../../src/http/middleware/connection.h"
#include "../../../src/http/server.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http;
using namespace musings::http::headers;
using namespace musings::http::middleware;

TEST(ConnectionTests, WhenRequestIsHttp10) {
    Request request;
    request.protocol = Protocol::HTTP_1_0;
    Response response;

    Connection middleware;
    middleware.handle(response, request);

    EXPECT_EQ(response.headers.connection, ConnectionHeader::Close);
}

TEST(ConnectionTests, WhenRequestIsHttp11) {
    Request request;
    request.protocol = Protocol::HTTP_1_1;
    Response response;

    Connection middleware;
    middleware.handle(response, request);

    EXPECT_EQ(response.headers.connection, ConnectionHeader::KeepAlive);
}

TEST(ConnectionTests, WhenRequestHasConnectionClose) {
    Request request;
    request.protocol = Protocol::HTTP_1_1;
    request.headers.connection = ConnectionHeader::Close;
    Response response;

    Connection middleware;
    middleware.handle(response, request);

    EXPECT_EQ(response.headers.connection, ConnectionHeader::Close);
}

TEST(ConnectionTests, WhenResponseClosing) {
    Request request;
    request.protocol = Protocol::HTTP_1_1;
    Response response;
    response.close();

    Connection middleware;
    middleware.handle(response, request);

    EXPECT_EQ(response.headers.connection, ConnectionHeader::Close);
}