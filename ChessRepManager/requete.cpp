#define _CRT_SECURE_NO_WARNINGS
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <nlohmann/json.hpp>
#include "requete.h"
#include "exceptions.h"
#include <cstdlib>
#include <vector>

using namespace std;
using json = nlohmann::json;

static json requeteLichess(const string& hote, const string& chemin,
                           const httplib::Params& params, const httplib::Headers& headers = {})
{
    httplib::Client cli(hote);

    auto res = cli.Get(chemin, params, headers);
    if (!res)
        throw LichessConnexionException("échec de connexion : " + httplib::to_string(res.error()));
    if (res->status == 404)
        throw LichessPositionException("position inconnue");
    if (res->status != 200)
        throw LichessConnexionException("erreur HTTP " + to_string(res->status) + " : " + res->body);

    return json::parse(res->body);
}

vector<Coup> Plateau::coupsPopulaires(size_t nb, const string& ratings) const
{
    const char* token = std::getenv("LICHESS_TOKEN");
    if (token == nullptr)
        throw LichessTokenException();

    httplib::Headers headers = { { "Authorization", string("Bearer ") + token } };
    httplib::Params params = {
        { "fen", toFEN() },{ "ratings", ratings },
        { "speeds", "blitz,rapid" },{ "moves", std::to_string(nb) }
    };

    json j = requeteLichess("https://explorer.lichess.org", "/lichess", params, headers);
    if (j["moves"].size() < nb)
        throw LichessPositionException("pas de coup n°" + to_string(nb) + " pour cette position");
    
    vector<Coup> coups(nb);

    for (size_t i = 0; i < nb; i++) {
        coups[i] = Coup(j["moves"][i]["uci"].get<string>());
    }

    return coups;
}

Coup Plateau::meilleurCoup() const
{
    json j = requeteLichess("https://lichess.org", "/api/cloud-eval", { { "fen", toFEN() } });

    const string ligne = j["pvs"][0]["moves"].get<string>();
    return Coup(ligne.substr(0, 4));
}
