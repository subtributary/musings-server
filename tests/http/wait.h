#pragma once
#include <asio/awaitable.hpp>
#include <asio/co_spawn.hpp>
#include <asio/io_context.hpp>
#include <asio/use_future.hpp>
#include <optional>
#include <utility>

/// Wraps an Asio awaitable to make it return an optional.
///
/// This is handy in combination of asio::use_future, because it requires a
/// default constructor that might not exist.
template<typename T, typename Executor>
asio::awaitable<std::optional<T>, Executor>
optional_result(asio::awaitable<T, Executor> task) {
    co_return std::optional<T>{co_await std::move(task)};
}

/// Waits on an Asio coroutine to make it synchronous.
///
/// This is required for GTests because it does not support co-routines.
template<typename T, typename Executor>
auto wait(asio::awaitable<T, Executor> task) {
    asio::io_context context;
    auto future = asio::co_spawn(
        context, optional_result(std::move(task)), asio::use_future);
    context.run();
    return std::move(future.get().value());
}

/// Specialization of `wait` for void Asio coroutines.
template<typename Executor>
void wait(asio::awaitable<void, Executor> task) {
    asio::io_context context;
    auto future = asio::co_spawn(context, std::move(task), asio::use_future);
    context.run();
    future.get();
}
