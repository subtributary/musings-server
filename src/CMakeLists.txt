find_package(asio CONFIG REQUIRED)
find_package(cxxopts CONFIG REQUIRED)
find_package(inja CONFIG REQUIRED)
find_package(md4c CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(yaml-cpp CONFIG REQUIRED)

add_library(musings_filesystem
    filesystem/file.cpp
    filesystem/filesystem.cpp
    filesystem/root.cpp
)
target_link_libraries(musings_filesystem PUBLIC musings_logging)

add_library(musings_http
    http/headers/accept-language.cpp
    http/headers/allow.cpp
    http/headers/connection.cpp
    http/headers/content-disposition.cpp
    http/headers/content-length.cpp
    http/headers/content-type.cpp
    http/headers/header.cpp
    http/middleware/connection.cpp
    http/middleware/head.cpp
    http/middleware/options.cpp
    http/encoding.cpp
    http/exceptions.cpp
    http/request.cpp
    http/response.cpp
    http/server.cpp
    http/socket-reader.cpp
    http/socket-writer.cpp
    http/uri.cpp
)
target_link_libraries(musings_http PUBLIC asio::asio)
target_link_libraries(musings_http PUBLIC musings_logging)
target_precompile_headers(musings_http PRIVATE <asio/awaitable.hpp>)
target_precompile_headers(musings_http PRIVATE <asio/ip/tcp.hpp>)

add_library(musings_logging
    logging/entry.cpp
    logging/logging.cpp
)

add_library(musings_markdown
    markdown/entities.cpp
    markdown/frontmatter.cpp
    markdown/line-reader.cpp
    markdown/markdown.cpp
    markdown/parser.cpp
)
target_link_libraries(musings_markdown PUBLIC md4c::md4c)
target_link_libraries(musings_markdown PUBLIC yaml-cpp::yaml-cpp)

add_library(musings_web
    web/router.cpp
    web/static-files.cpp
    web/template.cpp
)
target_link_libraries(musings_web PUBLIC pantor::inja)
target_link_libraries(musings_web PUBLIC musings_filesystem)
target_link_libraries(musings_web PUBLIC musings_http)

add_library(musings_root
    config.cpp
    post-viewer.cpp
)
target_link_libraries(musings_root PRIVATE cxxopts::cxxopts)
target_link_libraries(musings_root PRIVATE nlohmann_json::nlohmann_json)
target_link_libraries(musings_root PUBLIC musings_markdown)
target_link_libraries(musings_root PUBLIC musings_web)

add_executable(musings-server main.cpp)
target_link_libraries(musings-server PRIVATE musings_root)
