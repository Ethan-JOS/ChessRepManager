#pragma once
#include <string>
#include <vector>
#include "coup.h"
#include "Partie.h"

class LichessException : std::exception {
	std::string info;
	public:
	LichessException(const std::string& i) : info(i) {}
	const char* what() const noexcept override { return info.c_str(); }
};
Coup coupLePlusJoue(const std::vector<Coup>& historique, const std::string& ratings);
Coup coupLePlusJoue(const Partie& partie, const std::string& ratings);