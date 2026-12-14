#include "Http.hpp"

drogon::HttpResponsePtr jsonResponse(const nlohmann::json& body, drogon::HttpStatusCode status) {
    auto resp = drogon::HttpResponse::newHttpResponse();
    resp->setStatusCode(status);
    resp->setContentTypeCode(drogon::CT_APPLICATION_JSON);
    // Replace invalid UTF-8 instead of throwing, so building a response can't fail.
    resp->setBody(body.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace));
    return resp;
}

drogon::HttpResponsePtr jsonError(drogon::HttpStatusCode status, const std::string& message) {
    return jsonResponse(nlohmann::json{{"error", message}}, status);
}
