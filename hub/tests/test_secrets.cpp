#include "Secrets.hpp"

#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;
using fs::perm_options;
using fs::perms;

static int failures = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK failed: " #cond \
                      << "\n";                                                   \
            ++failures;                                                          \
        }                                                                        \
    } while (0)

// Fresh, empty test directory (deleted at the start of each test).
static fs::path freshDir(const std::string& name) {
    fs::path dir = fs::temp_directory_path() / "hub_test_secrets" / name;
    fs::remove_all(dir);
    fs::create_directories(dir);
    return dir;
}

static fs::path writeKey(const fs::path& dir, const std::string& text, perms mode) {
    fs::path file = dir / "hermes.key";
    std::ofstream(file, std::ios::binary) << text;
    fs::permissions(file, mode, perm_options::replace);
    return file;
}

static const perms ownerRw = perms::owner_read | perms::owner_write;

static bool loadThrows(const fs::path& file) {
    bool threw = false;
    try {
        loadKey(file);
    } catch (const std::exception&) {
        threw = true;
    }
    return threw;
}

static void testValidKey() {
    auto file = writeKey(freshDir("valid"), "abcdef123456\n", ownerRw);
    CHECK(loadKey(file) == "abcdef123456");
}

static void testOthersRead() {
    auto file = writeKey(freshDir("others_read"), "abcdef123456\n",
                         ownerRw | perms::others_read);
    CHECK(loadThrows(file));
}

static void testEmptyKey() {
    auto file = writeKey(freshDir("empty"), "", ownerRw);
    CHECK(loadThrows(file));
}

static void testMissingKey() {
    auto dir = freshDir("missing");
    CHECK(loadThrows(dir / "hermes.key"));
}

static void testRedactLong() {
    std::string r = redact("abcdef123456");
    CHECK(r == "abcd…");
    CHECK(r.find("123456") == std::string::npos);
}

static void testRedactShort() {
    CHECK(redact("abc") == "****");
}

int main() {
    testValidKey();
    testOthersRead();
    testEmptyKey();
    testMissingKey();
    testRedactLong();
    testRedactShort();
    if (failures == 0) {
        std::cout << "test_secrets: all passed\n";
    }
    return failures == 0 ? 0 : 1;
}
