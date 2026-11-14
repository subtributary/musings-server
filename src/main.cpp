#include <crow.h>
#include <iostream>

#include "app/config.h"
#include "http/server.h"

// I will handle this so that I can set the route
#define CROW_DISABLE_STATIC_DIR

namespace {
    //
}

int main(int argc, char** argv) {
    musings::app::Config config;

    try {
        config.loadFromArgs(argc, argv);
    } catch (const std::exception &ex) {
        std::cerr << "Error processing arguments: " << ex.what() << std::endl;
        std::cerr << "Use --help to view usage." << std::endl;
        return EXIT_FAILURE;
    }

    if (config.wants_help()) {
        config.print_help(std::cout);
        return EXIT_SUCCESS;
    }

    try {
        auto configPath = config.content_path() / "_config.json";
        std::ifstream configFile(configPath);
        config.loadFromConfig(configFile);
    } catch (const std::exception &ex) {
        std::cerr << "Error processing content configuration: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }

    std::clog << "Finished loading configuration." << std::endl;

    std::clog << "Started loading dependencies." << std::endl;
    std::clog << "Finished loading dependencies." << std::endl;

    musings::http::Server server;
    server.add_static_route("/_static", config.theme_path() / "static");

    crow::SimpleApp app;
    std::clog << "Started setting up routes." << std::endl;
    app.static_directory(config.theme_path() / "static");
    app.static_file("/_static", config.theme_path() / "static");
    CROW_ROUTE(app, "/_css/<path>", handleAssets(config.theme_path() / "css"));
    std::clog << "Finished setting up routes." << std::endl;

    std::clog << "Listening at " << config.bind_address() << ":" << config.bind_port() << std::endl;
    app
        .bindaddr(config.bind_address())
        .port(config.bind_port())
        .multithreaded()
        .run();
}
