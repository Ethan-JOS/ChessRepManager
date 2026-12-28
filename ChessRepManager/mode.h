#pragma once
#include "repertoire.h"

class Mode {
public:
	virtual ~Mode() = default;

	virtual bool montreCoups() const { return false; }
	virtual void jouerCoup(Repertoire* repCourant, const Coup c) = 0;
	virtual void sauvegarder(const Repertoire* repCourant);
};

class Edition : public Mode {
public:
	bool montreCoups() const override { return true; }
	void jouerCoup(Repertoire* repCourant, Coup c) override;
	void sauvegarder(const Repertoire* repCourant) override;
};

class Entrainement : public Mode {
public:
	void jouerCoup(Repertoire* repCourant, Coup c) override;
};