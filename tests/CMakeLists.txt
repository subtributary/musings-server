find_package(GTest CONFIG REQUIRED)

add_executable(musings-tests
    filesystem/file.cpp
    filesystem/mock-filesystem.cpp
    filesystem/root.cpp
    http/headers/allow.cpp
    http/headers/accept-language.cpp
    http/headers/connection.cpp
    http/headers/content-length.cpp
    http/headers/transfer-encoding.cpp
    http/middleware/connection.cpp
    http/middleware/head.cpp
    http/middleware/options.cpp
    http/encoding.cpp
    http/request.cpp
    http/response.cpp
    http/server.cpp
    http/uri.cpp
    logging/entry.cpp
    logging/sanitized.cpp
    markdown/entities.cpp
    markdown/frontmatter.cpp
    markdown/line-reader.cpp
    markdown/markdown.cpp
    web/router.cpp
    web/static-files.cpp
    web/template.cpp
    config.cpp
)
target_link_libraries(musings-tests PRIVATE
    musings_filesystem
    musings_http
    musings_logging
    musings_markdown
    musings_web
    musings_root)
target_link_libraries(musings-tests PRIVATE GTest::gmock_main)
target_precompile_headers(musings-tests PRIVATE <gtest/gtest.h> <gmock/gmock.h>)

include(GoogleTest)
gtest_discover_tests(musings-tests)
