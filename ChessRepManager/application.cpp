#include "application.h"
#include <sstream>
#include "console.h"
#include "requete.h"

const Repertoire& Application::getRepertoire() const {
	if (repCourant == nullptr) throw std::logic_error("aucun répertoire sélectionné");
	return *repCourant;
}

void Application::setRep(const std::string& nom) {
	const std::string nomRep = nom + ".rep";
	auto [it, nouveau] = reps.try_emplace(nomRep, Repertoire(nomRep));
	repCourant = &(it->second);
	if (nouveau) charger();
}

std::string Application::traiterCommande(const std::string& entree) {
	if (repCourant == nullptr) return "Aucun répertoire sélectionné.";
	Repertoire& repertoire = *repCourant;

	if (entree == "rem") repertoire.remonter();

	if (entree == "rem" || entree == "hist") {
		std::stringstream f;
		f << repertoire.getHistorique();
		return f.str();
	}

	if (entree == "fen") {
		return "FEN : " + repCourant->getPlateau().toFEN(repCourant->getTour());
	}

	if (entree == "save") {
		try
		{
			sauvegarder();
		}
		catch (const std::exception& e)
		{
			return e.what();
		}
	return "";
	}

	try {
		repertoire.jouerCoup(entree);
		Coup coup = coupLePlusJoue(repertoire, "1600,1800");
		repertoire.jouerCoup(coup);
	}
	catch (const std::exception& e) {
		return e.what();
	}
	return "";
}
