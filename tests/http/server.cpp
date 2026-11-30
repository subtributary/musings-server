#include "../../src/http/server.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http;

namespace {
    struct SentinelMiddleware : Middleware {
        bool called = false;
        void handle(Response& response, const Request& request) override {
            called = true;
        }
    };
}

TEST(ServerTest, ResponseUsesSameProtocolAsRequest) {
    {
        Server server{"::1", 0};

        Request request;
        request.protocol = Protocol::HTTP_1_0;
        Response response = server.handle(request);

        EXPECT_EQ(response.protocol, Protocol::HTTP_1_0);
    }
    {
        Server server{"::1", 0};

        Request request;
        request.protocol = Protocol::HTTP_1_1;
        Response response = server.handle(request);

        EXPECT_EQ(response.protocol, Protocol::HTTP_1_1);
    }
}

TEST(ServerTest, CallsMiddleware) {
        Server server{"::1", 0};
    SentinelMiddleware sentinel;
    server.use(&sentinel);

    Request request;
    auto _ = server.handle(request);

    EXPECT_TRUE(sentinel.called);
}