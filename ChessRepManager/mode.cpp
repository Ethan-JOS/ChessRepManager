#include "Mode.h"
#include "repertoire.h"
#include <vector>
#include "exceptions.h"
using namespace std;

void Mode::sauvegarder(const Repertoire* repCourant) {
	throw CommandeException();
}

void Edition::jouerCoup(Repertoire* repCourant, Coup c) {
	repCourant->jouerCoup(c);
}

void Edition::sauvegarder(const Repertoire* repCourant) {
	repCourant->sauvegarder();
}

void Entrainement::jouerCoup(Repertoire* repCourant, Coup c) {
	std::vector<Coup> coups = repCourant->getCoupsSuivants();
	for (int i = 0; i < coups.size(); i++) {
		if (coups[i] == c) {
			repCourant->jouerCoup(c);
			return;
		}
	}
	throw(CoupHorsRepertoireException());
}