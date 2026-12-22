#pragma once
#include <optional>
#include <string>
#include "enums.h"
#include <iostream>

class CoupException : public std::exception {
	std::string info;
public:
	explicit CoupException(const std::string& i) : info(i) {}
	const char* what() const noexcept override { return info.c_str(); }
};

class CoupFormatException : public CoupException {
public:
	explicit CoupFormatException(const std::string& i) : CoupException("Erreur de format : " + i) {}
};

class Coup {
	std::uint64_t dep = 0;
	std::uint64_t dest = 0;

	std::optional<Piece> piece;
public:
	Coup() = default;
	explicit Coup(const std::string& uci);

	std::string toUCI() const;
	std::string toALG() const;
	std::uint64_t getDep() const { return dep; }
	std::uint64_t getDest() const { return dest; }
	const std::optional<Piece>& getPiece() const {return piece;}

	void setPiece(Piece p) {piece = p;}

	bool operator==(const Coup& o) const { return dep == o.dep && dest == o.dest; }
};

std::string bitVersCase(std::uint64_t bit);   // ex. "e4" ; bit ne doit pas être nul
std::ostream& operator<<(std::ostream& f, const Coup& c);