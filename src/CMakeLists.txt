find_package(asio CONFIG REQUIRED)
find_package(cxxopts CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_library(musings_http
    http/headers/accept-language.cpp
    http/headers/allow.cpp
    http/headers/connection.cpp
    http/headers/content-length.cpp
    http/headers/header.cpp
    http/middleware/connection.cpp
    http/middleware/head.cpp
    http/middleware/options.cpp
    http/exceptions.cpp
    http/request.cpp
    http/response.cpp
    http/server.cpp
    http/socket-reader.cpp
    http/socket-writer.cpp
)
target_link_libraries(musings_http PRIVATE asio::asio)

add_library(musings_root
    config.cpp
)
target_link_libraries(musings_root PRIVATE cxxopts::cxxopts)
target_link_libraries(musings_root PRIVATE nlohmann_json::nlohmann_json)
target_link_libraries(musings_root PRIVATE musings_http)

add_executable(musings_server main.cpp)
target_link_libraries(musings_server PRIVATE musings_http musings_root)
