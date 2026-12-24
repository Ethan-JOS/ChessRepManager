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
	if (nouveau) repCourant->charger();
}

void Application::switchMode() {
	Mode* m;
	if (typeid(*mode) == typeid(Edition)) m = new Entrainement;
	else m = new Edition;
	delete mode;
	mode = m;
}

std::string Application::infos() {
	std::stringstream s;
	s << "Répertoire actuel : " << getNomRepertoire() << "\n\n";
	s << getRepertoire().getPlateau();
	s << mode ->infos(repCourant);

	return s.str();
}

std::string Application::traiterCommande(const std::string& entree) {
	try {
		if (entree == "mode") {
			switchMode();
			return "";
		}
		
		if (entree == "rem") repCourant->remonter(2);

		if (entree == "rem" || entree == "hist") {
			std::stringstream f;
			f << repCourant->getCheminCourant();
			return f.str();
		}

		if (entree == "fen") {
			return "FEN : " + repCourant->getPlateau().toFEN();
		}

		return mode->traiterCommande(entree, repCourant);
	}
	catch (const std::exception& e) {
		return e.what();
	}
}
