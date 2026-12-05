#pragma once
#include <vector>
#include "coup.h"

class CoupIllegalException : public CoupException {
public:
	CoupIllegalException() : CoupException("Coup illégal") {}
	explicit CoupIllegalException(const std::string& i) : CoupException("Coup illégal : " + i) {}
};

class Plateau {
	uint64_t piecesB[6];
	uint64_t piecesN[6];
	public:
	Plateau(const uint64_t* B = nullptr, const uint64_t* N = nullptr);
	explicit Plateau(const std::vector<Coup>& coups);
	void jouerCoup(const Coup& c, Couleur coul);

	const uint64_t getPieces (const Couleur c, const Piece p) const;

};

