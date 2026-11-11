# Musings HTTP Library

The HTTP library implements the HTTP protocol.

## Using the library

In your main code, create a `Server` (in "server.h").
Pass its constructor a port and your request handler.
To enter the listening loop, call `run()` on the server object.
It will continue indefinitely.

Unparsable requests are handled for you by the HTTP library.
If a request can be parsed, it is sent to your request handler.
You should parse those requests and return appropriate responses.

### Warnings

* Request headers formats are not validated.
* Target URIs are not validated.

### Example

```c++
#include "request.h"
#include "response.h"
#include "server.h"

Response handler(Request request) {
    return Response::for_request(request);
}

int main() {
    Server server(8080, handler);
    server.run();
}
```
