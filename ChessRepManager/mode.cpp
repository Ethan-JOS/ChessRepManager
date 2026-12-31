#include "Mode.h"
#include "repertoire.h"
#include <vector>
#include  <random>
#include <ctime>
#include "exceptions.h"
using namespace std;

void Mode::sauvegarder(const Repertoire* repertoire) {
	throw CommandeException();
}

void Edition::jouerCoup(Repertoire* repertoire, Coup c) {
	repertoire->jouerCoup(c);
}

void Edition::sauvegarder(const Repertoire* repertoire) {
	repertoire->sauvegarder();
}

void Entrainement::jouerCoup(Repertoire* repertoire, Coup c) {
	std::vector<Coup> coups = repertoire->getCoupsSauvegardes();
	for (int i = 0; i < coups.size(); i++) {
		if (coups[i] == c) {
			repertoire->jouerCoup(c);

			std::vector<Coup> coupsAdversaire = repertoire->getCoupsSauvegardes();
			if (coupsAdversaire.empty()) return; 
			std::srand(std::time(0));
			Coup reponse = coupsAdversaire[std::rand() % coupsAdversaire.size()];
			repertoire->jouerCoup(reponse);
			return;
		}
	}
	throw(CoupHorsRepertoireException());
}