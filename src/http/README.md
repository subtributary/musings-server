# Musings HTTP Library

The HTTP library implements as much of the HTTP protocol that is needed by Musings.
It wraps the Asio library and presents a more targeted interface.

## Using the library

Create a derived class from `Server` and override the `handle` method.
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
#include "response.h"
#include "server.h"

class MyServer : public Server {
protected:
    MyServer(int port) : Server(port) {}
    Response handle(const Request& request) override {
        return Response::for_request(request);
    }
};

int main() {
    MyServer server(8080);
    server.run();
}
```
