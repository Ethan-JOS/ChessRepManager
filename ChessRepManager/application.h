#pragma once
#include <fstream>
#include <map>
#include <string>
#include "repertoire.h"

class Application {
	std::map<std::string, Repertoire> reps;
	Repertoire* repCourant = nullptr;

public:
	const Repertoire& getRepertoire() const;
	const std::string& getNomRepertoire() const { return getRepertoire().getNom(); }

	void setRep(const std::string& nom);
	std::string traiterCommande(const std::string& entree);

	void sauvegarder() const;
	void charger();
};
