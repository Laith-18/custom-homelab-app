#include "Config.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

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
    fs::path dir = fs::temp_directory_path() / "hub_test_config" / name;
    fs::remove_all(dir);
    fs::create_directories(dir);
    return dir;
}

static void writeConfig(const fs::path& dir, const std::string& text) {
    std::ofstream(dir / "config.json") << text;
}

static bool loadThrows(const fs::path& dir) {
    bool threw = false;
    try {
        loadConfig(dir);
    } catch (const std::exception&) {
        threw = true;
    }
    return threw;
}

static void testMissingFile() {
    auto dir = freshDir("missing");
    Config c = loadConfig(dir);
    CHECK(c.port == 8787);
    CHECK(c.bindAddress == "127.0.0.1");
}

static void testOnlyPort() {
    auto dir = freshDir("only_port");
    writeConfig(dir, R"({"port": 9000})");
    Config c = loadConfig(dir);
    CHECK(c.port == 9000);
    CHECK(c.bindAddress == "127.0.0.1");
    CHECK(c.hermesUrl == "http://127.0.0.1:8642");
}

static void testNotJson() {
    auto dir = freshDir("not_json");
    writeConfig(dir, "not json");
    CHECK(loadThrows(dir));
}

static void testPortWrongType() {
    auto dir = freshDir("port_string");
    writeConfig(dir, R"({"port": "abc"})");
    CHECK(loadThrows(dir));
}

static void testPortOutOfRange() {
    auto dir = freshDir("port_range");
    writeConfig(dir, R"({"port": 70000})");
    CHECK(loadThrows(dir));
}

int main() {
    testMissingFile();
    testOnlyPort();
    testNotJson();
    testPortWrongType();
    testPortOutOfRange();
    if (failures == 0) {
        std::cout << "test_config: all passed\n";
    }
    return failures == 0 ? 0 : 1;
}
