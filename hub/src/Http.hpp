#pragma once

#include <drogon/HttpResponse.h>
#include <nlohmann/json.hpp>

#include <string>

drogon::HttpResponsePtr jsonResponse(const nlohmann::json&, drogon::HttpStatusCode = drogon::HttpStatusCode::k200OK);

// A JSON response of {"error": message} with the given status code.
drogon::HttpResponsePtr jsonError(drogon::HttpStatusCode status, const std::string& message);
