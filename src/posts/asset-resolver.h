#pragma once
#include <string>

namespace musings::posts {
    class AssetResolver {
    public:
        virtual ~AssetResolver();

        virtual std::string resolve(std::string uri) const;
    };
}
