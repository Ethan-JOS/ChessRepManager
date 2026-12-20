#include "application.h"
#include <fstream>
#include <stdexcept>

using namespace std;

void Application::sauvegarder() const {
	ofstream fichier(repCourant->getNom());
	if (!fichier.is_open()) throw runtime_error("Echec à l'ouverture du fichier");
	
	repCourant->sauvegarder(fichier);
}

void Application::charger() {
	ifstream fichier(repCourant->getNom());
	if (!fichier.is_open()) return;

	repCourant->charger(fichier);
}
