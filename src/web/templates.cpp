#include "templates.h"
#include <string>
#include "logging.h"

using namespace musings::web;

Templates::Templates() {
}

void Templates::add(const std::string& name, std::string_view contents) {
    try {
        if (!templates_.insert({name, env_.parse(contents)}).second)
            throw std::runtime_error("template insertion failed");
    } catch (const inja::ParserError& ex) {
        error("Template could not be parsed.")
            .field("name", name)
            .field("ex.what()", ex.what());
        throw;
    }
}

std::string Templates::render(const std::string& name, const ViewModel& vm) {
    auto it = templates_.find(name);
    if (it == templates_.end())
        throw std::logic_error("template does not exist");

    return env_.render(it->second, vm.to_json());
}
