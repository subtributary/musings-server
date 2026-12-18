#include "template.h"
#include <string>
#include "logging.h"

using namespace musings::web;

Template Template::load(const filesystem::Root& root, std::string_view name) {
    auto file = root.find(name);
    if (!file) {
        error("The template file does not exist.")
            .field("name", name)
            .field("root", root.path().string());
        throw std::runtime_error("template file does not exist");
    }

    Template tmpl{file->read()};

    for (const auto& f : root.list_files("include"))
        tmpl.add(f.path().filename(), f.read());

    return tmpl;
};

Template::Template(std::string_view contents) {
    env_.set_search_included_templates_in_files(false);

    try {
        template_ = env_.parse(contents);
    } catch (const inja::ParserError& ex) {
        error("The template could not be parsed.")
            .field("ex.what()", ex.what());
        throw;
    }
}

void Template::add(const std::string& name, std::string_view contents) {
    try {
        auto tmpl = env_.parse(contents);
        env_.include_template(name, tmpl);
    } catch (const inja::ParserError& ex) {
        error("The template could not be parsed.")
            .field("name", name)
            .field("ex.what()", ex.what());
        throw;
    }
}

std::string Template::render(const ViewModel& vm) {
    return env_.render(template_, vm.to_json());
}
