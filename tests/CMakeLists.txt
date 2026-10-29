find_package(GTest CONFIG REQUIRED)

add_executable(musings_tests
    app/config.cpp
    http/request.cpp
    http/response.cpp
)

target_link_libraries(musings_tests PRIVATE musings_core)
target_link_libraries(musings_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(musings_tests)
