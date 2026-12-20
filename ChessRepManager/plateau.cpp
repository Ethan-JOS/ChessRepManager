#include "plateau.h"

Plateau::Plateau(const std::vector<Coup>& coups) {
	Couleur tour = Blanc;
	for (const Coup& c : coups) {
		jouerCoup(c, tour);
		tour = !tour;
	}
}

void Plateau::jouerCoup(const Coup& c, Couleur coul) {
	Pieces& joueur = (coul == Blanc) ? piecesB : piecesN;
	Pieces& adv = (coul == Blanc) ? piecesN : piecesB;
	const std::uint64_t dep = c.getDep();
	const std::uint64_t dest = c.getDest();

	std::size_t i = 0;
	while (i < joueur.size() && !(joueur[i] & dep)) i++;
	if (i == joueur.size()) throw CoupIllegalException("aucune pièce de cette couleur sur la case de départ");

	for (std::uint64_t pieces : joueur)
		if (pieces & dest) throw CoupIllegalException("case d'arrivée occupée par une de ses propres pièces");

	for (std::uint64_t& pieces : adv)
		pieces &= ~dest;

	joueur[i] &= ~dep;
	joueur[i] |= dest;
}

std::uint64_t Plateau::getPieces(Couleur c, Piece p) const {
	return (c == Blanc) ? piecesB[p] : piecesN[p];
}
