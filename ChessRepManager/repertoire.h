#pragma once
#include <memory>
#include <string>
#include <vector>
#include <fstream>
#include "coup.h"
#include "enums.h"
#include "noeud.h"
#include "plateau.h"

class Repertoire {
	std::string nom;

	std::unique_ptr<Noeud> racine = std::make_unique<Noeud>();
	Noeud* courant = racine.get();

	Plateau plateau;
	Couleur tour = Blanc;

public:
	explicit Repertoire(const std::string& nom, const std::string& coups = "");
	Repertoire(const std::string& nom, const std::vector<Coup>& coups);

	const std::string& getNom() const { return nom; }
	const Plateau& getPlateau() const { return plateau; }
	Couleur getTour() const { return tour; }

	std::vector<Coup> getHistorique() const;

	void jouerCoup(const Coup& c);
	void jouerCoup(const std::string& uci);

	void remonter();

	void sauvegarder(std::ostream& f) const;
	void charger(std::istream& f);
};
