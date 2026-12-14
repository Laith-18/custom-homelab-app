#include "Config.hpp"
#include "Secrets.hpp"
#include <drogon/drogon.h>
#include <iostream>
#include "SystemStats.hpp"
#include "Routes.hpp"

int main() {
    try {
        const Config config = loadConfig(defaultConfigDir());

        // Spec rule 2: the Hub only ever listens on loopback.
        if (config.bindAddress != "127.0.0.1") {
            std::cerr << "the Hub only listens on 127.0.0.1\n";
            return 1;
        }

        const std::string key = loadKey(config.keyFile);

        std::cerr << "Hub starting on 127.0.0.1:" << config.port
                  << ", key " << redact(key) << "\n";

        drogon::app()
            .addListener(config.bindAddress, static_cast<uint16_t>(config.port))
            .setThreadNum(4);

        SystemStats stats;
        stats.snapshot(); // prime the stats so the first API call has a valid snapshot
        registerRoutes(stats);

        // Request log: one line per request, e.g. "GET /api/system 200".
        drogon::app().registerPostHandlingAdvice(
            [](const drogon::HttpRequestPtr& req, const drogon::HttpResponsePtr& resp) {
                std::cerr << req->methodString() << " " << req->path() << " "
                          << static_cast<int>(resp->statusCode()) << "\n";
            });

        drogon::app().run(); // blocks until Ctrl+C
    } catch (const std::exception& e) {
        std::cerr << "startup failed: " << e.what() << "\n";
        return 1;
    }
    return 0;
}


