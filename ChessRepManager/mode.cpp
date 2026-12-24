#include "Mode.h"
#include "repertoire.h"
#include <sstream>
#include "console.h"

std::string Edition::infos(const Repertoire* repCourant) {
	std::stringstream info;
	std::vector<Coup> coups = repCourant->getCoupsSuivants();
	for (int i = 0; i < coups.size(); i++) {
		info << "[" << i + 1 << "] : " << coups[i] << "\n";
	}
	info << "\n";
	return info.str();
}

std::string Edition::traiterCommande(const std::string entree, Repertoire* repCourant) {
	if (entree == "save") repCourant->sauvegarder();
	else if (entree == "b") {
		Coup coup = repCourant->getPlateau().meilleurCoup();
		repCourant->jouerCoup(coup);
	}
	else if (entree.empty()) {
		Coup coup = repCourant->getPlateau().coupPopulaire(1, "1600,1800");
		repCourant->jouerCoup(coup);
	}
	else repCourant->jouerCoup(entree);
	return "";
}

std::string Entrainement::infos(const Repertoire* repCourant) {
	std::string info = "Nombre de coups permis : ";
	info += std::to_string(repCourant->getCoupsSuivants().size());
	info += "\n\n";
	return info;
}

std::string Entrainement::traiterCommande(const std::string entree, Repertoire* repCourant) {
	std::vector<Coup> coups = repCourant->getCoupsSuivants();
	for (int i = 0; i < coups.size(); i++) {
		if (coups[i].toUCI() == entree) {
			repCourant->jouerCoup(entree);
			return "";
		}
	}
	return "Incorrect\n";
}