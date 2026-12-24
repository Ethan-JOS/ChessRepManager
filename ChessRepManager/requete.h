#pragma once
#include <string>
#include <vector>
#include "coup.h"
#include "repertoire.h"

class LichessException : public std::exception {
	std::string info;
public:
	explicit LichessException(const std::string& i) : info(i) {}
	const char* what() const noexcept override { return info.c_str(); }
};
