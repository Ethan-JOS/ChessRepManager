#include "repertoire.h"
#include "exceptions.h"
#include <fstream>

void Repertoire::jouerCoup(Coup& c) {
	plateau.jouerCoup(c);
	courant = &courant->ajouterEnfant(c);
}

void Repertoire::jouerCoup(const std::string& uci) {
	Coup c(uci);
	jouerCoup(c);
}

std::vector<Coup> Repertoire::getCheminCourant() const {
	std::vector<Coup> chemin;
	Noeud* curseur = courant;
	while (curseur->getParent() != nullptr) {
		chemin.insert(chemin.begin(), curseur->getCoup());
		curseur = curseur -> getParent();
	}
	return chemin;
}

void Repertoire::remonter(size_t nb_coups) {
	if(courant == racine.get()) throw RacineException();
	for (size_t i = 0; i < nb_coups; i++) {
		courant = courant->getParent();
		if(courant == racine.get()) break;
	}
	plateau = Plateau(getCheminCourant());
}

