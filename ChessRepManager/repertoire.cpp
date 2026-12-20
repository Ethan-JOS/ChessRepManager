#include "repertoire.h"
#include <fstream>

Repertoire::Repertoire(const std::string& nom, const std::string& coups) : nom(nom) {
	for (std::size_t i = 0; i < coups.size(); i += 4) {
		jouerCoup(coups.substr(i, 4));
	}
}

Repertoire::Repertoire(const std::string& nom, const std::vector<Coup>& coups) : nom(nom) {
	for (const Coup& c : coups) {
		jouerCoup(c);
	}
}

void Repertoire::jouerCoup(const Coup& c) {
	plateau.jouerCoup(c, tour);
	courant = &courant->ajouterEnfant(c);
	tour = !tour;
}

void Repertoire::jouerCoup(const std::string& uci) {
	jouerCoup(Coup(uci));
}

std::vector<Coup> Repertoire::getHistorique() const {
	std::vector<Coup> hist;
	Noeud* curseur = courant;
	while (curseur->getParent() != nullptr) {
		hist.insert(hist.begin(), curseur->getCoup());
		curseur = curseur -> getParent();
	}
	return hist;
}

void Repertoire::remonter() {
	if(courant->getParent() == racine.get()) throw ("Vous êtes à la racine");
	courant = courant->getParent()->getParent();
	plateau = Plateau(getHistorique());
}

void Repertoire::sauvegarder(std::ostream& f) const {
	racine->ecrire(f);
}

void Repertoire::charger(std::istream& f) {
	auto nouveau = std::make_unique<Noeud>();
	nouveau->lire(f);

	racine = std::move(nouveau);
	courant = racine.get();
	plateau = Plateau();
	tour = Blanc;
}
