#pragma once
#include <inja/json.hpp>

namespace musings::web {
    struct ViewModel {
        virtual ~ViewModel() {}

        virtual inja::json to_json() const {
            return {};
        }
    };
}
