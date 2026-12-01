#include "config.h"

#include <cxxopts.hpp>
#include <fstream>
#include <iostream>

using namespace musings;

namespace {
    cxxopts::Options create_options() {
        cxxopts::Options options(
            "Musings Server",
            "Serve markdown content as a website.");
        options.add_options()
            (
                "h,help",
                "Print help"
            )
            (
                "address",
                "Address to listen at",
                cxxopts::value<std::string>()->default_value(
                    Config::default_bind_address)
            )
            (
                "p,port",
                "Port to listen on",
                cxxopts::value<int>()->default_value(
                    std::to_string(Config::default_bind_port))
            )
            (
                "content",
                "Path to website content",
                cxxopts::value<std::string>()->default_value(
                    Config::default_content_path)
            )
            (
                "theme",
                "Path to website theme",
                cxxopts::value<std::string>()->default_value(
                    Config::default_theme_path)
            )
        ;
        return options;
    }
}

void Config::load(int argc, char** argv) {
    try {
        load_from_args(argc, argv);
    } catch (const std::exception &ex) {
        std::cerr << "Error parsings arguments: " << ex.what() << std::endl;
        std::cerr << "Use --help to view options." << std::endl;
        throw;
    }

    if (wants_help)
        return;

    try {
        auto path = content_path / "_config.json";
        std::ifstream file(path);
        load_from_config(file);
    } catch (const std::exception &ex) {
        std::cerr << "Error parsing config file: " << ex.what() << std::endl;
        throw;
    }
}

void Config::load_from_args(int argc, char** argv) {
    auto args = create_options().parse(argc, argv);
    bind_address = args["address"].as<std::string>();
    bind_port = args["port"].as<int>();
    content_path = args["content"].as<std::string>();
    theme_path = args["theme"].as<std::string>();
    wants_help = args["help"].count();
}

void Config::load_from_config(std::istream& in) {
    // todo
    // auto json = nlohmann::json::parse(in);
    // if (auto locales = json.find("locales"); locales != json.end())
    //    _locales = locales->get<std::vector<std::string>>();
}

void Config::print_help(std::ostream& out) const {
    out << create_options().help();
}
