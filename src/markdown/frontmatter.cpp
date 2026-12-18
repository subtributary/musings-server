#include "frontmatter.h"
#include <yaml-cpp/yaml.h>

#include "line-reader.h"

using namespace musings::markdown;

ParsedFrontmatter musings::markdown::parse_frontmatter(
    std::string_view input)
{
    ParsedFrontmatter result;
    YAML::Node data = YAML::Load(std::string(input));

    if (auto title = data["title"]; title)
        result.title = title.as<std::string>();
    if (auto summary = data["summary"]; summary)
        result.summary = summary.as<std::string>();

    return result;
}

std::pair<std::string_view, std::string_view>
musings::markdown::split_frontmatter(std::string_view input) {
    LineReader reader(input);
    if (reader.read() != "---")
        return {{}, input};

    std::size_t fm_start = reader.pos();
    std::size_t fm_end = fm_start;

    while (!reader.eof()) {
        std::size_t line_start = reader.pos();
        std::string_view line = reader.read();

        if (line == "---" || line == "...") {
            std::size_t content_start = reader.pos();
            return {
                input.substr(fm_start, fm_end - fm_start),
                input.substr(content_start),
            };
        }

        fm_end = line_start + line.length();
    }

    return {{}, input};
}
