#pragma once
#include <fstream>
#include <string>
#include "repertoire.h"
#include "mode.h"

class Application {
	Repertoire* repertoire = nullptr;
	Mode* mode = new Edition;

	Application() = default;
	~Application() { delete repertoire; delete mode; }
public:
	Application(const Application& app) = delete;
	Application& operator=(const Application& app) = delete;

	static Application& donneInstance() {
		static Application app;
		return app;
	}

	const Repertoire& getRepertoire() const;
	const std::string& getNomRepertoire() const { return getRepertoire().getNom(); }

	void setRepertoire(const std::string& nom);

	bool montreCoups() const { return mode->montreCoups(); }
	void remonter(const size_t nb_coups);
	void sauvegarder();
	void jouerCoup(Coup c);
	void jouerMeilleurCoup();
	void jouerCoupEnregistre(const size_t num);
	void jouerCoupPopulaire();
	void ajouterCommentaire(const std::string& com);
	void switchMode();


};

