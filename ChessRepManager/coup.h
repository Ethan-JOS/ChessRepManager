#pragma once
#include<string>
#include "enums.h"

class CoupException : public std::exception {
	std::string info;
public:
	CoupException() = default;
	CoupException(const std::string& i) : info(i) {}
	const char* what() const noexcept override { return info.c_str(); }
};

class CoupFormatException : public CoupException {
public:
	CoupFormatException() : CoupException("Erreur de format") {}
	explicit CoupFormatException(const std::string& i) : CoupException("Erreur de format : " + i) {}
};

class Plateau;

class Coup {

	Piece piece;
	uint64_t dest;
	uint64_t dep;
public:
	Coup(const std::string& UCI);
	
	std::string toUCI() const;
	const uint64_t getDep() const { return dep; }
	const uint64_t getDest() const { return dest; }
};

