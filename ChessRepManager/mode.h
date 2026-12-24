#pragma once
#include <string>
#include "repertoire.h"

class Mode {
public:
	virtual ~Mode() = default;

	virtual std::string infos(const Repertoire* repCourant) = 0;
	virtual std::string traiterCommande(const std::string entree, Repertoire* repCourant) = 0;

};

class Edition : public Mode {
public:
	std::string infos(const Repertoire* repCourant) override;
	std::string traiterCommande(const std::string entree, Repertoire* repCourant) override;
};

class Entrainement : public Mode {
public:
	std::string infos(const Repertoire* repCourant) override;
	std::string traiterCommande(const std::string entree, Repertoire* repCourant) override;
};