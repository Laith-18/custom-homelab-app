#include "Routes.hpp"
#include "Http.hpp"
#include "ScopeTimer.hpp"
#include "Version.hpp"

#include <drogon/drogon.h>

#include <functional>
#include <iostream>

void registerRoutes(SystemStats& stats) {
    drogon::app().registerHandler(
        "/api/system",
        [&stats](const drogon::HttpRequestPtr&,
                 std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            // Build the response inside the try, but call the callback exactly once,
            // after it. Calling it inside the try could run it twice if it threw.
            drogon::HttpResponsePtr response;
            try {
                Snapshot snap;
                {
                    // Times only the snapshot, not building the response.
                    ScopeTimer timer("api/system snapshot");
                    snap = stats.snapshot();
                }
                response = jsonResponse(toJson(snap));
            } catch (const std::exception& e) {
                // Log the details server-side; the client only gets a generic message.
                std::cerr << "Error in /api/system route: " << e.what() << std::endl;
                response = jsonError(drogon::k500InternalServerError, "stats unavailable");
            }
            callback(response);
        },
        {drogon::Get});

    drogon::app().registerHandler(
        "/api/health",
        [](const drogon::HttpRequestPtr&,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            // Step 2 fills in the real Hermes and Docker values.
            nlohmann::json body = {
                {"hub", "up"},
                {"hermes", "unknown"},
                {"docker", "unknown"},
                {"version", version()},
            };
            callback(jsonResponse(body));
        },
        {drogon::Get});
}
