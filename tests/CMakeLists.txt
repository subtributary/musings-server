find_package(GTest CONFIG REQUIRED)

add_executable(musings_tests
    http/headers/allow.cpp
    http/headers/accept-language.cpp
    http/headers/connection.cpp
    http/headers/content-length.cpp
    http/headers/transfer-encoding.cpp
    http/middleware/connection.cpp
    http/middleware/head.cpp
    http/middleware/options.cpp
    http/request.cpp
    http/response.cpp
    http/server.cpp
    config.cpp
)

target_link_libraries(musings_tests PRIVATE musings_root)
target_link_libraries(musings_tests PRIVATE musings_http)
target_link_libraries(musings_tests PRIVATE GTest::gmock_main)

include(GoogleTest)
gtest_discover_tests(musings_tests)
