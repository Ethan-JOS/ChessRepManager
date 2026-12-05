#include "coup.h"
#include "plateau.h"
#include "Partie.h"
#include <vector>
#include <iostream>
#include <cstring>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include "console.h"
void initConsole() {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
#endif
}

void effacerEcran() {
	std::cout << "\x1b[2J\x1b[H" << std::flush;   // efface l'écran, curseur en haut à gauche
}

void BitToStr(uint8_t ligne, char c, char* buffer) {
	for (int i = 0; i < 8; i++) {
		if (ligne % 2) {
			buffer[i] = c;
		}
		ligne >>= 1;
	}
	return;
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
		memset(&output, '.', 8);
		output[8] = '\0';
		for (Piece piece = Pawn; piece <= King; piece++) {
			ligneB = (l & p.getPieces(Blanc, piece)) >> 8 * decalage;
			ligneN = (l & p.getPieces(Noir, piece)) >> 8 * decalage;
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

std::ostream& operator<<(std::ostream& f, const Partie& p) {
	f<<p.getPlateau()<<"\n\n";
	if (!p.getHistorique().empty())
		f << "Dernier coup joué : " << p.getHistorique().back() << " | ";
	f << "Trait aux " << ((p.getTour() == Blanc) ? "blancs." : "noirs.") << "\n";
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