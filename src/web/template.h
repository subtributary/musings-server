#pragma once

#include <inja/inja.hpp>

#include "viewmodel.h"
#include "../filesystem/root.h"

namespace musings::web {
    class Template {
        inja::Environment env_;
        inja::Template template_;

    public:
        /// Loads the template with the specified file name,
        /// and adds the files in the "include" directory to it.
        static Template load(
            const filesystem::Root& root,
            std::string_view name);

        Template(std::string_view contents);

        /// Adds a template that may be included by the main template.
        void add(const std::string& name, std::string_view contents);

        /// Render the main template to a string.
        std::string render(const ViewModel& vm);
    };
}
