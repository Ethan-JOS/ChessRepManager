#include "console.h"
#include "application.h"
#include <iostream>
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

std::ostream& operator<<(std::ostream& f, const Coup& c) {
	f << c.toUCI();
	return f;
}

std::ostream& operator<<(std::ostream& f, const Plateau& p) {
	for (int i = 7; i >= 0; i--) {
		f << "     ";
		for (char ch : p.rangee(i)) {
			f << ch << ' ';
		}
		f << "\n";
	}
	f << "\n";
	return f;
}

std::ostream& operator<<(std::ostream& f, const Repertoire& repertoire) {
	f<<repertoire.getPlateau()<<"\n\n";
	const std::vector<Coup> hist = repertoire.getHistorique();
	if (!hist.empty())
		f << "Dernier coup joué : " << hist.back() << " | ";
	f << "Trait aux " << ((repertoire.getTour() == Blanc) ? "blancs." : "noirs.") << "\n";
	return f;
}

std::ostream& operator<<(std::ostream& f, const std::vector<Coup>& hist) {
	for (std::size_t i = 0; i < hist.size(); i += 2) {
		f << i / 2 + 1 << ". " << hist[i];
		if (i + 1 < hist.size()) f << ' ' << hist[i + 1];
		f << '\n';
	}
	return f;
}

int lancerConsole() {
	initConsole();
	Application app;
	std::string message, entree;

	std::cout<< "Quel répertoire souhaitez vous modifier ? ";
	if (!std::getline(std::cin, entree)) return 0;
	app.setRep(entree);

	while (true) {
		effacerEcran();
		std::cout<<"Répertoire actuel : "<<app.getNomRepertoire()<<"\n\n";
		std::cout << app.getRepertoire();
		if (!message.empty()) std::cout << message << "\n";
		std::cout << "Votre coup (e pour quitter) : ";

		if (!std::getline(std::cin, entree) || entree == "e") break;
		message = app.traiterCommande(entree);
	}
	return 0;
}
