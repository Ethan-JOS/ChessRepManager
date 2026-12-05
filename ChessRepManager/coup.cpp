#include "coup.h"
#include<cmath>
#include <string>
#include <cstdint>

#include<iostream>

static int indice_1(std::uint64_t x) {
    int i = 0;
    while (!(x & 1)) {
        x >>= 1;
        ++i;
    }
    return i;
}

static uint64_t caseVersBit(char file, char rang) {
    if (file < 'a' || file > 'h' || rang < '1' || rang > '8')
        throw CoupFormatException();

    int col = file - 'a';
    int lig = rang - '1';
    return 1ULL << (8 * lig + col);
}


static std::string bitVersCase(uint64_t num) {
    std::string str;

    int ind_dec_dep = indice_1(num);
    str += (char)(ind_dec_dep % 8 + 'a');
    str += (char)(ind_dec_dep / 8 + '1');

    return str;
}

Coup::Coup(const std::string& UCI) {
    if (UCI.size() != 4)
        throw CoupFormatException("format UCI attendu (ex. e2e4)");

    dep = caseVersBit(UCI[0], UCI[1]);
    dest = caseVersBit(UCI[2], UCI[3]);
}

std::string Coup::toUCI() const {
	std::string UCI;

    UCI += bitVersCase(dep);
    UCI += bitVersCase(dest);
	return UCI;
}

