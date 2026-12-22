#include "plateau.h"

static void BitsToStr(uint8_t ligne, char c, char* buffer) {
	for (int i = 0; i < 8; i++) {
		if (ligne % 2) {
			buffer[i] = c;
		}
		ligne >>= 1;
	}
}

Plateau::Plateau(const std::vector<Coup>& coups) {
	Couleur tour = Blanc;
	for (auto c : coups) {
		jouerCoup(c, tour);
		tour = !tour;
	}
}

void Plateau::jouerCoup(Coup& c, Couleur coul) {
	Pieces& piecesJoueur = (coul == Blanc) ? piecesB : piecesN;
	Pieces& piecesAdv = (coul == Blanc) ? piecesN : piecesB;
	const std::uint64_t dep = c.getDep();
	const std::uint64_t dest = c.getDest();

	std::size_t p = 0;
	while (p < piecesJoueur.size() && !(piecesJoueur[p] & dep)) p++;
	if (p == piecesJoueur.size()) throw CoupIllegalException("aucune pièce de cette couleur sur la case de départ");
	c.setPiece(static_cast<Piece>(p));

	//ROQUE (noté roi -> sa propre tour : e1h1, e1a1, e8h8, e8a8)
	if (p == King && (piecesJoueur[Rook] & dest)) {
		roquer(piecesJoueur, dep, dest);
		compterCoup(coul, false);
		return;
	}

	for (std::uint64_t pieces : piecesJoueur)
		if (pieces & dest) throw CoupIllegalException("case d'arrivée occupée par une de ses propres pièces");

	piecesJoueur[p] &= ~dep;
	piecesJoueur[p] |= dest;

	//ACTUALISER ROQUES
	roques &= ~(dep|dest);

	//PRISE EN PASSANT

	if (p == Pawn && dest == caseSautee) {
		if (coul == Blanc) piecesAdv[Pawn] &= ~(dest >> 8);
		else piecesAdv[Pawn] &= ~(dest << 8);
	}

	caseSautee = 0;
	if (p == Pawn) {
		if (coul == Blanc && dest == dep << 16) caseSautee = dep << 8;
		if (coul == Noir && dest == dep >> 16) caseSautee = dep >> 8;
	}

	bool capture = false;
	for (std::uint64_t& pieces : piecesAdv) {
		if (pieces & dest) capture = true;
		pieces &= ~dest;
	}

	compterCoup(coul, capture || p == Pawn);
}

void Plateau::compterCoup(Couleur coul, bool remiseAZero) {
	demiCoups = remiseAZero ? 0 : demiCoups + 1;
	if (coul == Noir) numCoup++;
}

void Plateau::roquer(Pieces& piecesJoueur, std::uint64_t roi, std::uint64_t tour) {
	if (!peutRoquer(static_cast<Roque>(roi | tour))) throw CoupIllegalException("Ce roque n'est plus autorisé");

	const bool petit = tour > roi;
	
	piecesJoueur[King] = petit ? roi << 2 : roi >> 2;
	piecesJoueur[Rook] &= ~tour;
	piecesJoueur[Rook] |= petit ? roi << 1 : roi >> 1;

	roques &= ~(roi | tour);
	caseSautee = 0;
}

std::string Plateau::rangee(int i) const {
	std::string cases(8, '.');
	for (Piece piece = Pawn; piece <= King; piece++) {
		BitsToStr(static_cast<uint8_t>(piecesB[piece] >> (8 * i)), toChar(piece, Blanc), cases.data());
		BitsToStr(static_cast<uint8_t>(piecesN[piece] >> (8 * i)), toChar(piece, Noir), cases.data());
	}
	return cases;
}

std::string Plateau::toFEN(Couleur trait) const {
	std::string fen;

	//Position des pièces vue du côté des blancs. Chaque rangée est décrite de la rangée 8 à la rangée 1.
	for (int i = 7; i >= 0; i--) {
		int vides = 0;
		for (char ch : rangee(i)) {
			if (ch == '.') {
				vides++;
				continue;
			}
			if (vides > 0) fen += std::to_string(vides);
			vides = 0;
			fen += ch;
		}
		if (vides > 0) fen += std::to_string(vides);
		if (i > 0) fen += '/';
	}
	
	//Trait : « w » s'il est aux blancs, « b » s'il est aux noirs ;
	fen += (trait == Blanc) ? " w " : " b ";

	//Roques encore possibles. Utiliser une combinaison de plusieurs lettres : « K » (les blancs peuvent du côté roi [petit roque]), « Q » (les blancs peuvent du côté dame [grand roque]), respectivement « k » et « q » pour les noirs. Si aucun des adversaires ne pourra plus roquer (définitivement) : « - » ;
	std::string droits;
	if (peutRoquer(RoqueBK)) droits += 'K';
	if (peutRoquer(RoqueBQ)) droits += 'Q';
	if (peutRoquer(RoqueNK)) droits += 'k';
	if (peutRoquer(RoqueNQ)) droits += 'q';
	fen += droits.empty() ? "-" : droits;

	//Case d'une prise en passant possible en notation algébrique. Si un pion vient de se déplacer de 2 pas, c'est la position « derrière » le pion. Sinon inscrire « - » ;
	fen += ' ' + (caseSautee ? bitVersCase(caseSautee) : "-");

	//Demi-coups : le nombre de demi-coups depuis la dernière capture ou le dernier mouvement de pion. Cela permet de savoir si la partie est nulle selon la règle des 50 coups ;
	fen += ' ' + std::to_string(demiCoups);

	//Coups : le nombre de coups complets. Il commence à 1 et est incrémenté de 1 après le coup des noirs.
	fen += ' ' + std::to_string(numCoup);

	return fen;
}

std::uint64_t Plateau::getPieces(Couleur c, Piece p) const {
	return (c == Blanc) ? piecesB[p] : piecesN[p];
}
