#include "file.h"

#include <format>
#include <map>

#include "logging.h"

using namespace musings::filesystem;

namespace {
    /// Mappings for files that may be used by Musings websites.
    ///
    /// The sources for these mappings are, in order of priority:
    /// - https://www.iana.org/assignments/media-types
    /// - https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/MIME_types/Common_types
    /// - Experience
    ///
    /// If a file type is unlikely to be used in a website, it is omitted.
    /// Such files should get the "application/octet-stream" mime type,
    /// and they should be sent as an attachment in the response.
    const std::map<std::string_view, std::string_view> mime_types = {
        {".json", "application/json"},
        {".webmanifest", "application/manifest+json"},
        {".wasm", "application/wasm"},

        {".aac", "audio/aac"},
        {".flac", "audio/flac"},
        {".m4a", "audio/mp4"},
        {".mid", "audio/x-midi"},
        {".midi", "audio/x-midi"},
        {".mp1", "audio/mpeg"},
        {".mp2", "audio/mpeg"},
        {".mp3", "audio/mpeg"},
        {".oga", "audio/ogg"},
        {".ogg", "audio/ogg"},
        {".spx", "audio/ogg"},
        {".opus", "audio/ogg"},
        {".wav", "audio/wav"},

        {".apng", "image/apng"},
        {".avif", "image/avif"},
        {".bmp", "image/bmp"},
        {".gif", "image/gif"},
        {".ico", "image/vnd.microsoft.icon"},
        {".jpg", "image/jpeg"},
        {".jpeg", "image/jpeg"},
        {".jfif", "image/jpeg"},
        {".jxl", "image/jxl"},
        {".pjpeg", "image/jpeg"},
        {".pjp", "image/jpeg"},
        {".png", "image/png"},
        {".svg", "image/svg+xml"},
        {".tif", "image/tiff"},
        {".tiff", "image/tiff"},
        {".weba", "video/weba"},
        {".webp", "image/webp"},

        {".otc", "font/collection"}, // per OpenType specification
        {".otf", "font/otf"},
        {".ttc", "font/collection"},
        {".ttf", "font/ttf"},
        {".woff", "font/woff"},
        {".woff2", "font/woff2"},

        {".css", "text/css"},
        {".htm", "text/html"},
        {".html", "text/html"},
        {".js", "text/javascript"},
        {".md", "text/markdown"},
        {".mjs", "text/javascript"},
        {".txt", "text/plain"},

        {".3gp", "video/3gpp"},
        {".3gpp", "video/3gpp"},
        {".3g2", "video/3gpp2"},
        {".3gpp2", "video/3gpp2"},
        {".avi", "video/x-msvideo"},
        {".m4v", "video/mp4"},
        {".mp4", "video/mp4"},
        {".mpg", "video/mpeg"},
        {".mpeg", "video/mpeg"},
        {".mp4", "video/mp4"},
        {".mpg4", "video/mp4"},
        {".ogv", "video/ogg"},
        {".webm", "video/webm"},
    };
}

std::string_view File::mime_type() const {
    std::string extension = path_.extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(),
        [](unsigned char c) { return std::tolower(c); });

    if (auto found = mime_types.find(extension); found != mime_types.end())
        return found->second;

    return "application/octet-stream";
}

std::string File::read() const {
    std::uintmax_t size = fs_->file_size(path_);
    if (size > max_size) {
        error("File is too large and will not be read.")
            .field("path", path_.string())
            .field("size", size)
            .field("max size:", max_size);
        throw std::runtime_error("file is too large");
    }

    return fs_->read(path_, size);
}
