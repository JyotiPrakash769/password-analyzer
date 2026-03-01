#include "crow.h"
#include "analyzer/entropy.hpp"
#include "analyzer/cracktime.hpp"
#include "analyzer/patterns.hpp"
#include "analyzer/dictionary.hpp"
#include "analyzer/generator.hpp"

using namespace analyzer;

int main() {
    crow::SimpleApp app;

    if (!DictionaryMatcher::load("data/common_passwords.txt")) {
        CROW_LOG_WARNING << "Could not load common_passwords.txt. Dictionary matching will be disabled.";
    }

    CROW_ROUTE(app, "/api/health")
    ([](){
        return crow::response(200, "OK");
    });

    CROW_ROUTE(app, "/api/analyze").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req){
        auto body = crow::json::load(req.body);
        if (!body || !body.has("password")) {
            return crow::response(400, "Missing 'password' field in JSON");
        }

        std::string password = body["password"].s();
        
        auto entropy = EntropyCalculator::calculate(password);
        
        double seconds = 0;
        std::string crack_time_str = CrackTimeEstimator::estimate(entropy.bits, seconds);
        
        auto patterns = PatternDetector::detect(password);
        
        bool is_common = DictionaryMatcher::is_common(password);
        bool has_common_sub = DictionaryMatcher::has_common_substring(password);
        
        crow::json::wvalue result;
        result["entropy"]["bits"] = entropy.bits;
        result["entropy"]["strength"] = entropy.strength;
        result["entropy"]["charset_size"] = entropy.charset_size;
        
        result["crack_time"]["display"] = crack_time_str;
        result["crack_time"]["seconds"] = seconds;
        
        result["dictionary"]["is_common_exact"] = is_common;
        result["dictionary"]["has_common_substring"] = has_common_sub;
        
        int risk_score = 0;
        
        std::vector<crow::json::wvalue> pattern_list;
        for (const auto& p : patterns) {
            crow::json::wvalue pw;
            pw["type"] = p.type;
            pw["value"] = p.value;
            pw["risk_score"] = p.risk_score;
            pattern_list.push_back(std::move(pw));
            risk_score += p.risk_score;
        }
        
        result["patterns"] = std::move(pattern_list);
        result["total_risk_score"] = risk_score;

        return crow::response(result);
    });

    CROW_ROUTE(app, "/api/generate").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req){
        PasswordGenerator::Options opts;
        
        auto body = crow::json::load(req.body);
        if (body) {
            if (body.has("length")) opts.length = body["length"].i();
            if (body.has("use_upper")) opts.use_upper = body["use_upper"].b();
            if (body.has("use_lower")) opts.use_lower = body["use_lower"].b();
            if (body.has("use_digits")) opts.use_digits = body["use_digits"].b();
            if (body.has("use_symbols")) opts.use_symbols = body["use_symbols"].b();
        }

        std::string new_pw = PasswordGenerator::generate(opts);
        
        crow::json::wvalue res;
        res["password"] = new_pw;
        return crow::response(res);
    });

    CROW_ROUTE(app, "/")
    ([](const crow::request&, crow::response& res) {
        res.set_static_file_info("public/index.html");
        res.end();
    });

    CROW_ROUTE(app, "/css/<string>")
    ([](const crow::request&, crow::response& res, std::string path) {
        res.set_static_file_info("public/css/" + path);
        res.end();
    });

    CROW_ROUTE(app, "/js/<string>")
    ([](const crow::request&, crow::response& res, std::string path) {
        res.set_static_file_info("public/js/" + path);
        res.end();
    });

    app.port(8080).multithreaded().run();
}
