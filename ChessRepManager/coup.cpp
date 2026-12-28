#include "coup.h"
#include "exceptions.h"

static int indice_1(std::uint64_t x) {
	int i = 0;
	while (!(x & 1)) {
		x >>= 1;
		++i;
	}
	return i;
}

static std::uint64_t caseVersBit(char file, char rang) {
	if (file < 'a' || file > 'h' || rang < '1' || rang > '8')
		throw CoupFormatException("case inconnue (attendu : de a1 à h8)");

	int col = file - 'a';
	int lig = rang - '1';
	return 1ULL << (8 * lig + col);
}

std::string bitVersCase(std::uint64_t bit) {
	int indice = indice_1(bit);

	std::string str;
	str += static_cast<char>(indice % 8 + 'a');
	str += static_cast<char>(indice / 8 + '1');
	return str;
}

Coup::Coup(const std::string& uci) {
	if (uci.size() != 4)
		throw CoupFormatException("format UCI attendu (ex. e2e4)");

	dep = caseVersBit(uci[0], uci[1]);
	dest = caseVersBit(uci[2], uci[3]);
}

std::string Coup::toUCI() const {
	if (dep == 0 || dest == 0) return "";
	return bitVersCase(dep) + bitVersCase(dest);
}

std::string Coup::toALG() const {
	if (dep == 0 || dest == 0) return "";
	std::string alg;
	if (piece && *piece != Pawn) alg += toChar(*piece);
	return alg + bitVersCase(dest);
}

std::ostream& operator<<(std::ostream& f, const Coup& c) {
	f << c.toUCI();
	return f;
}
