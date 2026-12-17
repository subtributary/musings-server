#pragma once
#include <asio/awaitable.hpp>
#include <asio/ip/tcp.hpp>
#include <asio/streambuf.hpp>
#include <istream>
#include <string>

namespace musings::http {
    /// Abstract class defining methods to read from a socket.
    class SocketReader {
    public:
        virtual ~SocketReader() = default;

        /// Whether the socket is open and can be read.
        virtual explicit operator bool() const = 0;

        /// Reads all data from the socket and ignores it.
        virtual asio::awaitable<void> drain() = 0;

        /// @throws std::length_error If the line is too long to be read.
        virtual asio::awaitable<std::string> read_line() = 0;

    protected:
        /// Helper function to read a line from a stream.
        /// Line endings can be CRLF or LF.
        static std::string read_line(std::istream& in);
    };

    /// Socket reader implementation for Asio sockets.
    class AsioSocketReader : public SocketReader {
        asio::ip::tcp::socket& socket_;
        asio::streambuf buffer_;
    public:
        AsioSocketReader(asio::ip::tcp::socket& socket, int buffer_size);
        explicit operator bool() const override { return socket_.is_open(); }
        asio::awaitable<void> drain() override;
        asio::awaitable<std::string> read_line() override;
    };
}