#include "console.h"
#include "application.h"
#include <iostream>
#include "coup.h"
#include "exceptions.h"
#include <sstream>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

void initConsole() {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
#endif
}

void effacerEcran() {
	std::cout << "\x1b[2J\x1b[H" << std::flush;
}

std::ostream& operator<<(std::ostream& f, const Plateau& p) {
	for (int i = 7; i >= 0; i--) {
		f << "     ";
		for (char ch : p.rangee(i)) {
			f << ch << ' ';
		}
		f << "\n";
	}
	f << "\n> Trait aux " << ((p.getTrait() == Blanc) ? "blancs" : "noirs") << "\n";
	return f;
}

std::ostream& operator<<(std::ostream& f, const std::vector<Coup>& chemin) {
	for (std::size_t i = 0; i < chemin.size(); i += 2) {
		f << i / 2 + 1 << ". " << chemin[i];
		if (i + 1 < chemin.size()) f << ' ' << chemin[i + 1];
		f << '\n';
	}
	return f;
}

static std::string traiterCommande(Application& app, const std::string& entree) {
	try {
		if (entree == "mode") {
			app.switchMode();
			return "";
		}

		if (entree == "rem") app.remonter(2);

		if (entree == "rem" || entree == "hist") {
			std::stringstream f;
			f << app.getRepertoire().getCheminCourant();
			return f.str();
		}

		if (entree == "fen") {
			return "FEN : " + app.getRepertoire().getPlateau().toFEN();
		}

		if (entree == "save") app.sauvegarder();
		else if (entree == "b") app.jouerMeilleurCoup();
		else if (entree.empty()) app.jouerCoupPopulaire();
		else if (isdigit(static_cast<unsigned char>(entree[0]))) app.jouerCoupEnregistre(stoi(entree));
		else if (entree.substr(0,4) == "com " && app.getRepertoire().getCourant()->getParent() != nullptr) app.ajouterCommentaire(entree.substr(4, entree.length() - 4));
		else app.jouerCoup(Coup(entree));
		return "";
	}
	catch (const std::exception& e) {
		return e.what();
	}
}

static void afficher(const Application& app) {
	const Repertoire& repertoire = app.getRepertoire();
	std::vector<Coup> coups = repertoire.getCoupsSauvegardes();

	std::cout << "Répertoire actuel : " << repertoire.getNom() << "\n\n";
	std::cout << repertoire.getPlateau();

	if (app.getRepertoire().getCourant()->getParent() != nullptr) std::cout << "Commentaires : " << repertoire.getCourant()->getCommentaire();
	std::cout<<"\n\n";

	if (app.montreCoups()) {
		for (std::size_t i = 0; i < coups.size(); i++) {
			std::cout << "[" << i + 1 << "] : " << coups[i] << "\n";
		}
		std::cout << "\n";
	}
	else std::cout << "Nombre de coups permis : " << coups.size() << "\n\n";
}

int lancerConsole() {
	initConsole();
	Application& app = Application::donneInstance();
	std::string message, entree;

	std::cout<< "Quel répertoire souhaitez vous modifier ? ";
	if (!std::getline(std::cin, entree)) return 0;
	app.setRepertoire(entree);

	while (true) {
		effacerEcran();

		afficher(app);
		if (!message.empty()) std::cout << message << "\n";
		std::cout << "Votre commande (e pour quitter) : ";

		if (!std::getline(std::cin, entree) || entree == "e") break;
		message = traiterCommande(app, entree);
	}
	return 0;
}
