#include "application.h"
#include <fstream>
#include <stdexcept>

using namespace std;

void Repertoire::sauvegarder() const {

	ofstream fichier(getNom());
	if (!fichier.is_open()) throw runtime_error("Echec à l'ouverture du fichier");

	racine->ecrire(fichier);
}

void Repertoire::charger() {
	ifstream fichier(getNom());
	if (!fichier.is_open()) return;
	
	auto nouveau = std::make_unique<Noeud>();
	nouveau->lire(fichier);

	racine = std::move(nouveau);
	courant = racine.get();
	plateau = Plateau();
}