#include "console.h"
#include "application.h"
#include <cstring>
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

static void BitToStr(uint8_t ligne, char c, char* buffer) {
	for (int i = 0; i < 8; i++) {
		if (ligne % 2) {
			buffer[i] = c;
		}
		ligne >>= 1;
	}
}

std::ostream& operator<<(std::ostream& f, const Coup& c) {
	f << c.toUCI();
	return f;
}

std::ostream& operator<<(std::ostream& f, const Plateau& p) {
	char output[9];
	uint8_t ligneB;
	uint8_t ligneN;
	int decalage = 7;
	for (Ligne l = l1; l >= l8; l++) {
		std::memset(output, '.', 8);
		output[8] = '\0';
		for (Piece piece = Pawn; piece <= King; piece++) {
			ligneB = static_cast<uint8_t>((l & p.getPieces(Blanc, piece)) >> (8 * decalage));
			ligneN = static_cast<uint8_t>((l & p.getPieces(Noir, piece)) >> (8 * decalage));
			BitToStr(ligneB, toChar(piece, Blanc), output);
			BitToStr(ligneN, toChar(piece, Noir), output);
		}
		decalage--;
		f << "     ";
		for (int i = 0; i < 8; i++) {
			f << output[i] << ' ';
		}
		f<<"\n";
		
	}
	f<<"\n";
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
