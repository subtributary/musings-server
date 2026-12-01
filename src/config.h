#pragma once
#include <cstdint>
#include <filesystem>
#include <string>

namespace musings {
    struct Config {
        static constexpr auto default_bind_address = "127.0.0.1";
        static constexpr auto default_bind_port = 8080;
        static constexpr auto default_content_path = "./content";
        static constexpr auto default_theme_path = "./theme";

        std::string bind_address = default_bind_address;
        std::uint16_t bind_port = default_bind_port;
        std::filesystem::path content_path = default_content_path;
        std::filesystem::path theme_path = default_theme_path;
        bool wants_help = false;

        /// Loads config from all sources.
        void load(int argc, char** argv);

        void load_from_args(int argc, char** argv);

        void load_from_config(std::istream& in);

        void print_help(std::ostream& out) const;
    };
}
