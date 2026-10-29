find_package(asio CONFIG REQUIRED)
find_package(cxxopts CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_library(musings_core
    app/config.cpp
    app/routes.cpp
    http/request.cpp
    http/response.cpp
)
target_link_libraries(asio PRIVATE asio::asio)
target_link_libraries(musings_core PRIVATE cxxopts::cxxopts)
target_link_libraries(musings_core PRIVATE nlohmann_json::nlohmann_json)

add_executable(musings_server main.cpp)
target_link_libraries(musings_server PRIVATE musings_core)
