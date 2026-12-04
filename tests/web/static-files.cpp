#include "../../src/web/static-files.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "../filesystem/mock-filesystem.h"

using namespace musings::filesystem;
using namespace musings::http;
using namespace musings::tests::filesystem;
using namespace musings::web;

TEST(StaticFiles, WhenPrefixMatches) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/_theme/css/main.css", 4);
    Request request;
    request.method = RequestMethod::Get;
    request.target = Uri("/_css/main.css");
    Response response;
    StaticFiles subject("/_", Root(fs, "/_theme"));

    bool handled = subject.handle(response, request);

    EXPECT_TRUE(handled);
    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_EQ(response.body.length(), 4);
}

TEST(StaticFiles, WhenPrefixDoesNotMatch) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/_theme/css/main.css", 4);
    Request request;
    request.method = RequestMethod::Get;
    request.target = Uri("/path");
    Response response;
    StaticFiles subject("/_", Root(fs, "/_theme"));

    bool handled = subject.handle(response, request);

    EXPECT_FALSE(handled);
}

TEST(StaticFiles, WhenFileNotFound) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_directory("/");
    Request request;
    request.method = RequestMethod::Get;
    request.target = Uri("/path");
    Response response;
    StaticFiles subject("/", Root(fs, "/"));

    bool handled = subject.handle(response, request);

    EXPECT_FALSE(handled);
}

TEST(StaticFiles, WhenFileTooLarge) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/large.txt", File::max_size + 1);
    Request request;
    request.method = RequestMethod::Get;
    request.target = Uri("/large.txt");
    Response response;
    StaticFiles subject("/", Root(fs, "/"));

    bool handled = subject.handle(response, request);

    EXPECT_TRUE(handled);
    EXPECT_EQ(response.code, ResponseCode::InternalServerError);
}

TEST(StaticFiles, WhenMethodGet) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/hello.txt", 5);
    Request request;
    request.method = RequestMethod::Get;
    request.target = Uri("/hello.txt");
    Response response;
    StaticFiles subject("/", Root(fs, "/"));

    bool handled = subject.handle(response, request);

    EXPECT_TRUE(handled);
    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_EQ(response.body.length(), 5);
}

TEST(StaticFiles, WhenMethodHead) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/hello.txt", 5);
    Request request;
    request.method = RequestMethod::Head;
    request.target = Uri("/hello.txt");
    Response response;
    StaticFiles subject("/", Root(fs, "/"));

    bool handled = subject.handle(response, request);

    EXPECT_TRUE(handled);
    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_EQ(response.headers.content_length, 5);
    EXPECT_TRUE(response.body.empty());
}

TEST(StaticFiles, WhenMethodOptions) {
    auto fs = std::make_shared<MockFileSystem>();
    fs->add_file("/hello.txt", 5);
    Request request;
    request.method = RequestMethod::Options;
    request.target = Uri("/hello.txt");
    Response response;
    StaticFiles subject("/", Root(fs, "/"));

    bool handled = subject.handle(response, request);

    EXPECT_TRUE(handled);
    EXPECT_EQ(response.code, ResponseCode::Ok);
    EXPECT_THAT(response.headers.allow.values(), testing::ElementsAre(
        headers::AllowHeader::Get,
        headers::AllowHeader::Head,
        headers::AllowHeader::Options
    ));
    EXPECT_EQ(response.headers.content_length, 0);
    EXPECT_TRUE(response.body.empty());
}