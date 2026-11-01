#pragma once
#include <string>
#include "../../src/http/socket.h"

class MockSocket : public musings::http::Socket {
    std::string data_;
    std::stringstream stream_;
public:
    MockSocket() = default;

    explicit MockSocket(std::string data) :
        data_(std::move(data)),
        stream_(data_)
    {}

    explicit operator bool() const override { return !!stream_; }

    asio::awaitable<std::string> read_line() override {
        co_return Socket::read_line(stream_);
    }

    std::string read() const { return stream_.str(); }

    asio::awaitable<void> write(std::string_view message) override {
        stream_ << message;
        co_return;
    }
};

// Utility function to wait on an asio awaitable.
template<typename T, typename AwaitableExecutor>
auto wait(asio::awaitable<T, AwaitableExecutor> task)
{
    asio::io_context context;
    std::future<T> future
        = asio::co_spawn(context, std::move(task), asio::use_future);
    context.run();
    return future.get();
}