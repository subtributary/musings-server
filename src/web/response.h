#pragma once

namespace musings::http {
    class Response;
}

namespace musings::web {
    /*
     * These classes are organized by category:
     * 1. Base response class
     * 2. OK responses
     * 3. Error responses
     */

    struct Response {
        virtual ~Response() = default;
        virtual http::Response to_http_response() const = 0;
    };

    /* OK responses */

    /// OK response with content disposition set to attachment.
    /// The response should be saved to the user's file system.
    class AttachmentResponse : public Response {
    };

    /// OK response with HTML content.
    class HtmlResponse : public Response {
    };

    /// OK response with content disposition set to inline.
    /// The response should be rendered in the browser.
    class InlineResponse : public Response {
    };

    /* Error responses */

    class BadRequestResponse : public Response {
    };

    class NotFoundResponse : public Response {
    public:
        http::Response to_http_response() const override;
    };

    class ServerErrorResponse : public Response {
    };
}