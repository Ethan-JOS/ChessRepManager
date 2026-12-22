#pragma once
#include <cstdint>

enum Couleur { Blanc, Noir };

constexpr Couleur operator!(Couleur c) {
	return static_cast<Couleur>(c ^ 1);
}

enum Piece { Pawn, Knight, Bishop, Rook, Queen, King };

inline Piece& operator++(Piece& p) {
	p = static_cast<Piece>(p + 1);
	return p;
}

inline Piece operator++(Piece& p, int) {
	Piece ancien = p;
	++p;
	return ancien;
}

inline char toChar(Piece p, Couleur c = Blanc) {
	char ch;
	switch (p) {
	case Pawn:   ch = 'P'; break;
	case Knight: ch = 'N'; break;
	case Bishop: ch = 'B'; break;
	case Rook:   ch = 'R'; break;
	case Queen:  ch = 'Q'; break;
	case King:   ch = 'K'; break;
	default:     return '?';
	}
	return (c == Blanc) ? ch : ch + ('a' - 'A');
}

enum Ligne : std::uint64_t {
	l1 = 0x00000000000000FF,
	l2 = 0x000000000000FF00,
	l3 = 0x0000000000FF0000,
	l4 = 0x00000000FF000000,
	l5 = 0x000000FF00000000,
	l6 = 0x0000FF0000000000,
	l7 = 0x00FF000000000000,
	l8 = 0xFF00000000000000
};

inline Ligne& operator--(Ligne& l) {
	l = static_cast<Ligne>(l >> 8);
	return l;
}

inline Ligne operator--(Ligne& l, int) {
	Ligne ancien = l;
	--l;
	return ancien;
}

enum Roque : std::uint64_t {
	RoqueBK = 0x0000000000000090,   // e1 + h1
	RoqueBQ = 0x0000000000000011,   // e1 + a1
	RoqueNK = 0x9000000000000000,   // e8 + h8
	RoqueNQ = 0x1100000000000000    // e8 + a8
};
