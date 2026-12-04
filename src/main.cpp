#include <format>
#include <fstream>
#include <iostream>

#include "config.h"
#include "http/server.h"
#include "web/router.h"
#include "web/static-files.h"

using namespace musings;

int main(int argc, char** argv) {
    Config config;
    try {
        config.load(argc, argv);
        if (config.wants_help) {
            config.print_help(std::cout);
            return EXIT_SUCCESS;
        }
    } catch (const std::exception& ex) {
        return EXIT_FAILURE;
    }

    std::clog << "Finished loading configuration:" << std::endl;
    std::clog << " - server address: " << config.bind_address << std::endl;
    std::clog << " - server port:    " << config.bind_port << std::endl;
    std::clog << " - content path:   " << config.content_path << std::endl;
    std::clog << " - theme path:     " << config.theme_path << std::endl;

    std::clog << "Loading dependencies..." << std::endl;
    filesystem::Root content_root(config.content_path);
    filesystem::Root theme_root(config.theme_path);
    std::clog << "Finished loading dependencies." << std::endl;

    std::clog << "Building server..." << std::endl;
    http::Server server(config.bind_address, config.bind_port);
    server.use<web::Router>()
        ->add<routes::StaticFiles>("/_", theme_root)
        ->add<routes::StaticFiles>("/", content_root);
    std::clog << "Finished building server." << std::endl;

    std::clog << "Starting server." << std::endl;
    server.run();
}
