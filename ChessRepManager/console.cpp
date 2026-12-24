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
	f << "Trait aux " << ((p.getTrait() == Blanc) ? "blancs." : "noirs.") << "\n";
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

int lancerConsole() {
	initConsole();
	Application& app = Application::donneInstance();
	std::string message, entree;

	std::cout<< "Quel répertoire souhaitez vous modifier ? ";
	if (!std::getline(std::cin, entree)) return 0;
	app.setRep(entree);

	while (true) {
		effacerEcran();

		std::cout << app.infos();
		if (!message.empty()) std::cout << message << "\n";
		std::cout << "Votre commande (e pour quitter) : ";

		if (!std::getline(std::cin, entree) || entree == "e") break;
		message = app.traiterCommande(entree);
	}
	return 0;
}
