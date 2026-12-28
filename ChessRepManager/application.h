#pragma once
#include <fstream>
#include <map>
#include <string>
#include "repertoire.h"
#include "mode.h"

class Application {
	std::map<std::string, Repertoire> reps;
	Repertoire* repCourant = nullptr;
	Mode* mode = new Edition;

	Application() = default;
	~Application() = default;
public:
	Application(const Application& app) = delete;
	Application& operator=(const Application& app) = delete;

	static Application& donneInstance() {
		static Application app;
		return app;
	}

	const Repertoire& getRepertoire() const;
	const std::string& getNomRepertoire() const { return getRepertoire().getNom(); }

	void setRep(const std::string& nom);

	bool montreCoups() const { return mode->montreCoups(); }
	void remonter(size_t nb_coups);
	void sauvegarder();
	void jouerCoup(Coup c);
	void jouerMeilleurCoup();
	void jouerCoupEnregistre(size_t num);
	void jouerCoupPopulaire();
	void switchMode();


};

