#define _CRT_SECURE_NO_WARNINGS
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <nlohmann/json.hpp>
#include "requete.h"
#include <cstdlib>

using namespace std;
using json = nlohmann::json;

static json requeteLichess(const string& hote, const string& chemin,
                           const httplib::Params& params, const httplib::Headers& headers = {})
{
    httplib::Client cli(hote);

    auto res = cli.Get(chemin, params, headers);
    if (!res)
        throw LichessException("échec de connexion : " + httplib::to_string(res.error()));
    if (res->status == 404)
        throw LichessException("position inconnue de Lichess");
    if (res->status != 200)
        throw LichessException("erreur HTTP " + to_string(res->status) + " : " + res->body);

    return json::parse(res->body);
}

Coup Plateau::coupPopulaire(int numero, const string& ratings) const
{
    const char* token = std::getenv("LICHESS_TOKEN");
    if (token == nullptr)
        throw LichessException("variable d'environnement LICHESS_TOKEN absente");

    httplib::Headers headers = { { "Authorization", string("Bearer ") + token } };
    httplib::Params params = {
        { "fen", toFEN() },{ "ratings", ratings },
        { "speeds", "blitz,rapid" },{ "moves", std::to_string(numero) }
    };

    json j = requeteLichess("https://explorer.lichess.org", "/lichess", params, headers);
    if (numero < 1 || j["moves"].size() < static_cast<size_t>(numero))
        throw LichessException("pas de coup n°" + to_string(numero) + " pour cette position");

    return Coup(j["moves"][numero - 1]["uci"].get<string>());
}

Coup Plateau::meilleurCoup() const
{
    json j = requeteLichess("https://lichess.org", "/api/cloud-eval", { { "fen", toFEN() } });

    const string ligne = j["pvs"][0]["moves"].get<string>();
    return Coup(ligne.substr(0, 4));
}
