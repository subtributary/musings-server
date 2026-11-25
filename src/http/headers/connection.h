#pragma once
#include "header.h"

namespace musings::http::headers {
    /// Connection header for requests and responses.
    class ConnectionHeader : public Header {
    public:
        enum Value {
            Unset, Close, KeepAlive,
        };

    private:
        Value value_ = Unset;
        bool valid_ = true;

    public:
        ConnectionHeader& operator=(Value value) noexcept {
            value_ = value;
            valid_ = true;
            return *this;
        }

        bool operator==(Value value) const noexcept {
            return value_ == value;
        }

        void clear() noexcept override {
            value_ = Unset;
            valid_ = true;
        }

        bool empty() const noexcept override {
            return value_ == Unset;
        }

        void parse(std::string_view value) noexcept override;

        bool valid() const noexcept override {
            return valid_;
        }

        void write(std::ostream& out) const noexcept override;
    };
}
