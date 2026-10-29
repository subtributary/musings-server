#include "config.h"

#include <algorithm>
#include <cxxopts.hpp>
#include <format>
#include <fstream>
#include <nlohmann/json.hpp>

using namespace musings::app;

namespace {
    constexpr auto DEFAULT_BIND_ADDRESS = "127.0.0.1";
    constexpr auto DEFAULT_BIND_PORT = 8080;
    constexpr auto DEFAULT_CONTENT_PATH = "./content";
    constexpr auto DEFAULT_THEME_PATH = "./theme";

    cxxopts::Options create_options() {
        cxxopts::Options options("Musings Server", "Serve markdown content as a website.");
        options.add_options()
            (
                "h,help",
                "Print help"
            )
            (
                "address",
                "Address to listen at",
                cxxopts::value<std::string>()->default_value(DEFAULT_BIND_ADDRESS)
            )
            (
                "p,port",
                "Port to listen on",
                cxxopts::value<int>()->default_value(std::to_string(DEFAULT_BIND_PORT))
            )
            (
                "content",
                "Path to website content",
                cxxopts::value<std::string>()->default_value(DEFAULT_CONTENT_PATH)
            )
            (
                "theme",
                "Path to website theme",
                cxxopts::value<std::string>()->default_value(DEFAULT_THEME_PATH)
            )
        ;
        return options;
    }
}

Config::Config() :
    _bind_address(DEFAULT_BIND_ADDRESS),
    _bind_port(DEFAULT_BIND_PORT),
    _content_path(DEFAULT_CONTENT_PATH),
    _theme_path(DEFAULT_THEME_PATH),
    _wants_help(false)
{}

void Config::loadFromArgs(int argc, char **argv) {
    auto options = create_options();
    auto args = options.parse(argc, argv);

    _bind_address = args["address"].as<std::string>();
    _bind_port = args["port"].as<int>();
    _content_path = args["content"].as<std::string>();
    _theme_path = args["theme"].as<std::string>();
    _wants_help = args.count("help");
}

void Config::loadFromConfig(std::istream &in) {
    auto json = nlohmann::json::parse(in);

    if (auto locales = json.find("locales"); locales != json.end()) {
        _locales = locales->get<std::vector<std::string>>();
    }
}

void Config::print_help(std::ostream& out) const {
    auto options = create_options();
    out << options.help();
}

