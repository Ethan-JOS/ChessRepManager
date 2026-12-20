#pragma once
#include <vector>
#include "coup.h"
#include "plateau.h"
#include "repertoire.h"

void initConsole();
void effacerEcran();
int lancerConsole();

std::ostream& operator<<(std::ostream& f, const Coup& c);
std::ostream& operator<<(std::ostream& f, const Plateau& p);
std::ostream& operator<<(std::ostream& f, const Repertoire& repertoire);
std::ostream& operator<<(std::ostream& f, const std::vector<Coup>& hist);
