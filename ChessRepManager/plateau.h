#pragma once
#include <array>
#include <vector>
#include "coup.h"

class CoupIllegalException : public CoupException {
public:
	explicit CoupIllegalException(const std::string& i) : CoupException("Coup illégal : " + i) {}
};

class Plateau {
public:
	using Pieces = std::array<std::uint64_t, 6>;

	Plateau() = default;
	Plateau(const Pieces& blancs, const Pieces& noirs) : piecesB(blancs), piecesN(noirs) {}
	explicit Plateau(const std::vector<Coup>& coups);

	void jouerCoup(const Coup& c, Couleur coul);

	std::uint64_t getPieces(Couleur c, Piece p) const;

private:
	Pieces piecesB{ 0x000000000000FF00, 0x0000000000000042, 0x0000000000000024, 0x0000000000000081, 0x0000000000000008, 0x0000000000000010 };
	Pieces piecesN{ 0x00FF000000000000, 0x4200000000000000, 0x2400000000000000, 0x8100000000000000, 0x0800000000000000, 0x1000000000000000 };
};
