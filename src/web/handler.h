#pragma once

namespace musings::web {
    class Request;
    class Response;

    class Handler {
    public:
        virtual ~Handler() = default;
        Response handle(const Request& request);
    };
}
