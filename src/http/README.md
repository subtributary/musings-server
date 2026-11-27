# Musings HTTP Library

The HTTP library implements as much of the HTTP protocol that is needed by Musings.

This library is not intended for use outside musings-server.

## Using the library

Create a `Server` then add the desired middleware.
To enter the listening loop, call `run()` on the server object.
It will continue indefinitely.

Some basic middlewares are included.
Call `Server.use_required()` first to add the required basic middlewares,
then add any additional middlewares that may be desired.

### Example

```c++
#include "http/middleware.h";
#include "http/request.h";
#include "http/response.h";
#include "http/server.h";

using namespace http;

struct MyMiddleware : Middleware {
    void handle(Response& response, const Request request) override {
        // Your middleware code goes here.
    }
};

int main() {
    MyMiddleware middleware;
    
    MyServer server(8080);
    server.use_required();
    server.use(&middleware);
    
    server.run();
}
```
