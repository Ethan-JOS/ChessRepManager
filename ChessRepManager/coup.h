#pragma once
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
public:
	Coup() = default;
	explicit Coup(const std::string& uci);

	std::string toUCI() const;
	std::uint64_t getDep() const { return dep; }
	std::uint64_t getDest() const { return dest; }

	bool operator==(const Coup&) const = default;
};

std::ostream& operator<<(std::ostream& f, const Coup& c);