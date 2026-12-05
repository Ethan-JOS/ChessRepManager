#pragma once
#include "Partie.h"
#include "enums.h"
#include "plateau.h"
#include <vector>
#include "coup.h"

using namespace std;



Partie::Partie(std::string hist) : tour(Blanc), plateau() {
	int i = 0;
	while (i < hist.size()) {
		jouerCoup(hist.substr(i, 4));
		i += 4;
	}
}

Partie::Partie(std::vector<Coup>& hist) : tour(Blanc), plateau() {
	for(Coup c:hist){
		jouerCoup(c);
	}
}

void Partie::jouerCoup(const Coup& c) {
	plateau.jouerCoup(c, tour);
	historique.push_back(c);
	tour = !tour;
}
void Partie::jouerCoup(const string& str) {
	Partie::jouerCoup(Coup(str));
}
void Partie::remonter(const std::size_t nb_tours) {
	historique.erase(historique.end() - nb_tours*2, historique.end());
	plateau = Plateau(historique);
}