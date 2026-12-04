# Logging

The logging library helps to ensure consistency in logging across the project.

## How to use it

The main interface of the logging library is in "logging.h".

```c++
#include "logging.h"
```

Before the first log entry, probably in the `main` function, call `musings::logging::initialize()`.
Log calls will do nothing before this function call.

```c++
musings::logging::initialize();
```

There are three different log levels and functions for each one:

 * `info("where", "This is useful information.");`
 * `warn("where", "Something went wrong, but it was worked around.");`
 * `error("where", "Something went wrong, and it could not be fixed.");`

Additional information can be provided for a log entry via `.field`.

```c++
info("logging", "this is useful information")
    .field("filename", "README.md")
    .field("section", "how to use it");
```

Don't worry about sanitizing the values — the logger does that for you.

### Recommendation

For consistent `where` values within a library, create a local "logger.h" file that wraps the three log functions.

For example:

```c++
#pragma once
#include "../logging/logging.h"

namespace musings::example {
    inline constexpr std::string_view log_category = "example";

    inline logging::Entry info(std::string_view what) {
        return logging::info(log_category, what);
    }

    inline logging::Entry warn(std::string_view what) {
        return logging::warn(log_category, what);
    }

    inline logging::Entry error(std::string_view what) {
        return logging::error(log_category, what);
    }
}
```

## How it works

The (intended) external interface for the logger is simple:

 * `void initialize();`
 * `Entry info(std::string_view where, std::string_view what);`
 * `Entry warn(std::string_view where, std::string_view what);`
 * `Entry error(std::string_view where, std::string_view what);`
 * `Entry& Entry::field(std::string_view name, T value);`

All of the rest of the code exists to support this interface.

The output stream is `nullptr` at startup to make logging opt-in.
This keeps unit test output clean.
Calling `initialize()` sets the output stream and enables logging.

Log functions return an `Entry` to manage the log entry.
When the entry is destructed, it outputs itself to the output stream.
This operation is synchronized between threads to prevent interleaving output.

All parameters of the log entry are sanitized before being output.
This is handled by the `std::formatter<Sanitized>` specialization in "sanitized.h".
Control characters, escape characters, and non-ASCII bytes are escaped using C++-style escape sequences.
