#pragma once
#include <vector>
#include "coup.h"
#include "plateau.h"
#include "Partie.h"

void initConsole();
void effacerEcran();
std::ostream& operator<<(std::ostream& f, const Coup& c);
std::ostream& operator<<(std::ostream& f, const Plateau& p);
std::ostream& operator<<(std::ostream& f, const Partie& p);
std::ostream& operator<<(std::ostream& f, const std::vector<Coup>& hist);
