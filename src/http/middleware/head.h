#pragma once
#include "base.h"

namespace musings::http::middleware {
    class Head : public Middleware {
    public:
        void handle(Response& response, const Request& request) override;
    };
}
