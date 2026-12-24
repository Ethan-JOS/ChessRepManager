#pragma once
#include <array>
#include <vector>
#include "coup.h"

class CoupIllegalException : public CoupException {
public:
	explicit CoupIllegalException(const std::string& i) : CoupException("Coup illégal : " + i) {}
};

class Plateau {
	using Pieces = std::array<std::uint64_t, 6>;

private:
	Pieces piecesB{ 0x000000000000FF00, 0x0000000000000042, 0x0000000000000024, 0x0000000000000081, 0x0000000000000008, 0x0000000000000010 };
	Pieces piecesN{ 0x00FF000000000000, 0x4200000000000000, 0x2400000000000000, 0x8100000000000000, 0x0800000000000000, 0x1000000000000000 };

	uint64_t caseSautee = 0;

	uint64_t roques = 0x9100000000000091;   // cases a1, e1, h1, a8, e8, h8

	int demiCoups = 0;   // depuis la dernière capture ou poussée de pion
	int numCoup = 1;     // augmente après chaque coup des noirs

	Couleur trait = Blanc;

	void roquer(Pieces& piecesJoueur, std::uint64_t roi, std::uint64_t tour);

public:

	Plateau() = default;
	Plateau(const Pieces& blancs, const Pieces& noirs) : piecesB(blancs), piecesN(noirs) {}
	explicit Plateau(const std::vector<Coup>& coups);

	Couleur getTrait() const { return trait; }
	bool peutRoquer(Roque r) const { return (roques & r) == r; }
	void jouerCoup(Coup& c);

	std::uint64_t getPieces(Couleur c, Piece p) const;

	std::string rangee(int i) const;   // i = 0 (1re rangée) à 7 (8e), '.' = case vide
	std::string toFEN() const;

	Coup coupPopulaire(int numero, const std::string& ratings) const;
	Coup meilleurCoup() const;
};
