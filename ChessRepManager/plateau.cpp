#include "plateau.h"
#include <string>
#include <vector>
#include <bitset>

Plateau::Plateau(const uint64_t* B, const uint64_t* N) {
	if (B != nullptr) {
		for (int i = 0; i < 6; i++) {
			piecesB[i] = B[i];
		}
	}
	else {
		piecesB[Pawn] = 0x000000000000FF00;
		piecesB[Knight] = 0x0000000000000042;
		piecesB[Bishop] = 0x0000000000000024;
		piecesB[Rook] = 0x0000000000000081;
		piecesB[Queen] = 0x0000000000000008;
		piecesB[King] = 0x0000000000000010;
	}
	if (N != nullptr) {
		for (int i = 0; i < 6; i++) {
			piecesN[i] = N[i];
		}
	}
	else {
		piecesN[Pawn] = 0x00FF000000000000;
		piecesN[Knight] = 0x4200000000000000;
		piecesN[Bishop] = 0x2400000000000000;
		piecesN[Rook] = 0x8100000000000000;
		piecesN[Queen] = 0x0800000000000000;
		piecesN[King] = 0x1000000000000000;
	}
}

Plateau::Plateau(const std::vector<Coup>& coups) : Plateau() {
	Couleur tour = Blanc;
	for (const Coup& c : coups) {
		jouerCoup(c, tour);
		tour = !tour;
	}
}

void Plateau::jouerCoup(const Coup& c, Couleur coul) {
	uint64_t* joueur = (coul == Blanc) ? piecesB : piecesN;
	uint64_t* adv = (coul == Blanc) ? piecesN : piecesB;
	uint64_t dep = c.getDep();
	uint64_t dest = c.getDest();

	int i = 0;
	while (i < 6 && !(joueur[i] & dep)) i++;
	if (i == 6) throw CoupIllegalException("aucune pièce de cette couleur sur la case de départ");

	for (int j = 0; j < 6; j++)
		if (joueur[j] & dest) throw CoupIllegalException("case d'arrivée occupée par une de ses propres pièces");

	for (int j = 0; j < 6; j++)
		adv[j] &= ~dest;

	joueur[i] &= ~dep;
	joueur[i] |= dest;
}

const uint64_t Plateau::getPieces(const Couleur c, const Piece p) const {
	return (c == Blanc) ? piecesB[p] : piecesN[p];
}
