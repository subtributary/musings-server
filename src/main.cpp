#include <format>
#include <iostream>

#include "config.h"
#include "logging.h"
#include "post-viewer.h"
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
    } catch (const std::exception&) {
        return EXIT_FAILURE;
    }

    logging::initialize();

    info("Finished loading configuration.")
        .field("bind_address", config.bind_address)
        .field("bind_port", config.bind_port)
        .field("content_path", config.content_path.string())
        .field("theme_path", config.theme_path.string());

    try {
        filesystem::Root content_root(config.content_path);
        filesystem::Root assets_root(config.theme_path / "assets");
        filesystem::Root templates_root(config.theme_path / "templates");

        http::Server server(config.bind_address, config.bind_port);
        server.use<web::Router>()
            ->add<web::StaticFiles>("/_assets/", assets_root)
            ->add<PostViewer>(content_root, templates_root)
            ->add<web::StaticFiles>("/", content_root);

        info("Starting server.");
        server.run();
    } catch (const std::exception& ex) {
        error("A fatal error occurred.")
            .field("ex.what()", ex.what());
        return EXIT_FAILURE;
    }
}
