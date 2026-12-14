#include "Secrets.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <system_error>

// The key must only ever be printed through redact().
std::string redact(const std::string& key) {
    if (key.size() <= 8) {
        return "****";
    }
    return key.substr(0, 4) + "…";
}

// No exception message below may contain the key or the file's contents.
std::string loadKey(const std::filesystem::path& keyFile) {
    namespace fs = std::filesystem;

    std::error_code ec;
    fs::file_status status = fs::status(keyFile, ec);
    if (ec || !fs::is_regular_file(status)) {
        throw std::runtime_error("key file missing");
    }

    using fs::perms;
    if ((status.permissions() & (perms::group_all | perms::others_all)) != perms::none) {
        throw std::runtime_error("key file must be chmod 600");
    }

    std::ifstream in(keyFile, std::ios::binary);
    if (!in) {
        throw std::runtime_error("key file could not be opened");
    }
    std::ostringstream contents;
    contents << in.rdbuf();
    std::string key = contents.str();

    // Strip trailing spaces and newlines.
    key.erase(key.find_last_not_of(" \t\r\n") + 1);

    if (key.empty()) {
        throw std::runtime_error("key file is empty");
    }

    return key;
}
