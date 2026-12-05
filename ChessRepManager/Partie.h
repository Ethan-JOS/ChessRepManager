#pragma once
#include "enums.h"
#include "plateau.h"
#include <vector>
#include "coup.h"

using namespace std;

class Partie {
	Plateau plateau;
	vector<Coup> historique;
	Couleur tour;
	
	public:
	Partie(string hist = "");
	Partie(std::vector<Coup>& hist);
	void jouerCoup(const Coup& c);
	void jouerCoup(const string& str);
	void remonter(const std::size_t nb_tours);

	const Plateau& getPlateau() const { return plateau; }
	const std::vector<Coup>& getHistorique() const { return historique; }
	const Couleur& getTour() const { return tour; }
};