#pragma once
#include "repertoire.h"

class Mode {
public:
	virtual ~Mode() = default;

	virtual bool montreCoups() const { return false; }
	virtual void jouerCoup(Repertoire* repertoire, const Coup c) = 0;
	virtual void sauvegarder(const Repertoire* repertoire);
};

class Edition : public Mode {
public:
	bool montreCoups() const override { return true; }
	void jouerCoup(Repertoire* repertoire, Coup c) override;
	void sauvegarder(const Repertoire* repertoire) override;
};

class Entrainement : public Mode {
public:
	void jouerCoup(Repertoire* repertoire, Coup c) override;
};