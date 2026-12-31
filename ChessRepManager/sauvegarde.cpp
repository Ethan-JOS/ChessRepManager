#include "application.h"
#include <fstream>
#include "exceptions.h"

using namespace std;

void Repertoire::sauvegarder() const {

	ofstream fichier(getNom());
	if (!fichier.is_open()) throw FichierOuvertureException(getNom());

	racine->ecrire(fichier);
	racine->setSauvegarde();
}

void Repertoire::charger() {
	ifstream fichier(getNom());
	if (!fichier.is_open()) return;
	
	auto nouveau = std::make_unique<Noeud>();
	nouveau->lire(fichier);
	nouveau->setSauvegarde();

	racine = std::move(nouveau);
	courant = racine.get();
	plateau = Plateau();
}