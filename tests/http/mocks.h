#pragma once
#include <string>
#include "../../src/http/socket.h"

class MockSocket : public musings::http::Socket {
    std::string data_;
    std::istringstream stream_;
public:
    explicit MockSocket(std::string data) :
        data_(std::move(data)),
        stream_(data_)
    {}
    explicit operator bool() const override { return !!stream_; }
    asio::awaitable<std::string> read_line() override {
        co_return Socket::read_line(stream_);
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