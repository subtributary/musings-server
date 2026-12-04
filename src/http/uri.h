#pragma once

#include <map>
#include <optional>
#include <string>

namespace musings::http {
    class Uri {
        std::string raw_;
        std::string path_;
        std::map<std::string, std::string> query_;

    public:
        static std::optional<Uri> parse(std::string_view raw);

        Uri() = default;
        Uri(const Uri&) = default;
        Uri(Uri&&) = default;
        Uri& operator=(const Uri&) = default;
        Uri& operator=(Uri&&) = default;

        /// @throws std::runtime_error If the URI cannot be parsed.
        explicit Uri(std::string_view raw);

        /// Raw still-encoded full URI.
        const std::string& raw() const { return raw_; }

        /// URL-decoded path part of the URI.
        const std::string& path() const { return path_; }

        /// Set the path.
        /// The parameter must not be already URL-encoded.
        void path(std::string_view path) { path_ = path; }

        /// URI-decoded query parameters of the URI.
        const std::string& query(const std::string& key) {
            // Yes, this creates a new empty one if it doesn't exist.
            // No, I don't care about a few extra bytes of memory usage.
            return query_[key];
        }

        std::string to_string() const;
    };
}