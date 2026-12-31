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

public:
	explicit Repertoire(const std::string& nom) : nom(nom) {}

	const std::string& getNom() const { return nom; }
	const Plateau& getPlateau() const { return plateau; }
	std::vector<Coup> getCoupsSuivants() const { return courant->getCoupsSuivants(); }
	std::vector<Coup> getCoupsSauvegardes() const { return courant->getCoupsSauvegardes(); }
	Noeud* getCourant() { return courant; }
	Noeud* getCourant() const { return courant; }
	std::vector<Coup> getCheminCourant() const;

	void jouerCoup(Coup& c);
	void jouerCoup(const std::string& uci);

	void remonter(size_t nb_coups = 2);

	void sauvegarder() const;
	void charger();
};
