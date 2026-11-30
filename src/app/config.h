#pragma once
#include <cstdint>
#include <cxxopts.hpp>
#include <string>
#include <vector>

namespace musings::app {
    class Config {
        // loaded from args:
        std::string _bind_address;
        std::uint16_t _bind_port;
        std::filesystem::path _content_path;
        std::filesystem::path _theme_path;
        bool _wants_help;

        // loaded from config:
        std::vector<std::string> _locales;

    public:
        Config();

        void loadFromArgs(int argc, char **argv);
        void loadFromConfig(std::istream &in);
        void print_help(std::ostream& out) const;

        const std::string& bind_address() const { return _bind_address; }
        std::uint16_t bind_port() const { return _bind_port; }
        const std::filesystem::path& content_path() const { return _content_path; }
        const std::filesystem::path& theme_path() const { return _theme_path; }
        bool wants_help() const { return _wants_help; }

        const std::vector<std::string>& locales() const { return _locales; }
    };
}
