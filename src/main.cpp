#include <format>
#include <fstream>
#include <iostream>

#include "config.h"
#include "http/server.h"

namespace {
    //
}

int main(int argc, char** argv) {
    musings::Config config;

    try {
        config.load_from_args(argc, argv);
    } catch (const std::exception &ex) {
        std::cerr << "Error parsings arguments: " << ex.what() << std::endl;
        std::cerr << "Use --help to view options." << std::endl;
        return EXIT_FAILURE;
    }

    if (config.wants_help) {
        config.print_help(std::cout);
        return EXIT_SUCCESS;
    }

    try {
        auto path = config.content_path / "_config.json";
        std::ifstream file(path);
        config.load_from_config(file);
    } catch (const std::exception &ex) {
        std::cerr << "Error parsing config file: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }

    std::clog << "Finished loading configuration:" << std::endl;
    std::clog << " - server address: " << config.bind_address << std::endl;
    std::clog << " - server port:    " << config.bind_port << std::endl;
    std::clog << " - content path:   " << config.content_path << std::endl;
    std::clog << " - theme path:     " << config.theme_path << std::endl;

    std::clog << "Loading dependencies..." << std::endl;
    std::clog << "Finished loading dependencies." << std::endl;

    std::clog << "Building server..." << std::endl;
    musings::http::Server server{config.bind_address, config.bind_port};
    std::clog << "Finished building server." << std::endl;

    std::clog << "Starting server." << std::endl;
    server.run();
}
