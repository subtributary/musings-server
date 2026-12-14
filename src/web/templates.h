#pragma once

#include <inja/inja.hpp>

#include "viewmodel.h"

namespace musings::web {
    class Templates {
        inja::Environment env_;
        std::map<std::string, inja::Template> templates_;

    public:
        Templates();

        /// Parses and adds a template to the collection.
        void add(const std::string& name, std::string_view contents);

        /// Renders the template that has the given name.
        std::string render(const std::string& name, const ViewModel& vm);
    };
}
