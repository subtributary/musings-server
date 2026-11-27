find_package(GTest CONFIG REQUIRED)

add_executable(musings_tests
    app/config.cpp
    http/headers/allow.cpp
    http/headers/accept-language.cpp
    http/headers/connection.cpp
    http/headers/content-length.cpp
    http/headers/transfer-encoding.cpp
    http/request.cpp
    http/response.cpp
    http/server.cpp
)

target_link_libraries(musings_tests PRIVATE musings_core)
target_link_libraries(musings_tests PRIVATE GTest::gmock_main)

include(GoogleTest)
gtest_discover_tests(musings_tests)
