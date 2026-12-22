#define _CRT_SECURE_NO_WARNINGS
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <nlohmann/json.hpp>
#include "requete.h"
#include <cstdlib>

using namespace std;
using json = nlohmann::json;

Coup coupLePlusJoue(const vector<Coup>& historique, const string& ratings)
{
    const char* token = std::getenv("LICHESS_TOKEN");
    if (token == nullptr)
        throw LichessException("variable d'environnement LICHESS_TOKEN absente");

    string play;
    for (const Coup& coup : historique)
        play += play.empty() ? coup.toUCI() : "," + coup.toUCI();

    httplib::Client cli("https://explorer.lichess.org");
    httplib::Headers headers = { { "Authorization", string("Bearer ") + token } };
    httplib::Params params = {
        { "play", play },{ "ratings", ratings },
        { "speeds", "blitz,rapid" },{ "moves", "1" }
    };

    auto res = cli.Get("/lichess", params, headers);
    if (!res)
        throw LichessException("échec de connexion : " + httplib::to_string(res.error()));
    if (res->status != 200)
        throw LichessException("erreur HTTP " + to_string(res->status) + " : " + res->body);

    json j = json::parse(res->body);
    if (j["moves"].empty())
        throw LichessException("aucun coup connu dans l'explorateur pour cette position");

    return Coup(j["moves"][0]["uci"].get<string>());
}

//Coup meilleurCoup(const vector<Coup>& historique)
//{
//    const char* token = std::getenv("LICHESS_TOKEN");
//    if (token == nullptr)
//        throw LichessException("variable d'environnement LICHESS_TOKEN absente");
//
//    string play;
//    for (const Coup& coup : historique)
//        play += play.empty() ? coup.toUCI() : "," + coup.toUCI();
//
//    httplib::Client cli("https://explorer.lichess.org");
//    httplib::Headers headers = { { "Authorization", string("Bearer ") + token } };
//    httplib::Params params = {
//        { "play", play },{ "moves", "1" }
//    };
//
//    auto res = cli.Get("/lichess", params, headers);
//    if (!res)
//        throw LichessException("échec de connexion : " + httplib::to_string(res.error()));
//    if (res->status != 200)
//        throw LichessException("erreur HTTP " + to_string(res->status) + " : " + res->body);
//
//    json j = json::parse(res->body);
//    if (j["moves"].empty())
//        throw LichessException("aucun coup connu dans l'explorateur pour cette position");
//
//    return Coup(j["moves"][0]["uci"].get<string>());
//}

Coup coupLePlusJoue(const Repertoire& repertoire, const string& ratings) {
    return coupLePlusJoue(repertoire.getHistorique(), ratings);
}

//Coup meilleurCoup(const Repertoire& repertoire) {
//    return meilleurCoup(repertoire.getHistorique());
//}
