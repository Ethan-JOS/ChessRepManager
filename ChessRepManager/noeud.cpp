#include "noeud.h"
#include <iostream>
#include <memory>
#include <vector>
#include "coup.h"

Noeud& Noeud::ajouterEnfant(const Coup& c) {
	for (const auto& enfant : enfants) {
		if (enfant->coup == c) {
			return *enfant;
		}
	}

	enfants.push_back(std::make_unique<Noeud>(c, this));
	return *enfants.back();
}

std::vector<Coup> Noeud::getCoupsSuivants() const {
	std::vector<Coup> coups(enfants.size());
	for (int i = 0; i < coups.size(); i++) {
		coups[i] = enfants[i].get()->getCoup();
	}
	return coups;
}


void Noeud::ecrire(std::ostream& f) const {
	if(enfants.empty()) return;

	for (int i = 0; i < enfants.size() - 1; i++) {
		f << "( " << enfants[i].get()->getCoup();
		enfants[i].get()->ecrire(f);
		f << ')';
	}
	f << ' ' << enfants.back().get()->getCoup();
	enfants.back().get()->ecrire(f);
}

void Noeud::lire(std::istream& f, bool branche) {
	Noeud* curseur = this;
	char c;
	while (f.get(c)) {
		if (c == ' ') {
			std::string uci(4, '\0');
			if (!f.read(uci.data(), 4)) throw CoupFormatException("coup incomplet dans le fichier");
			curseur = &curseur->ajouterEnfant(Coup(uci));
		}
		else if (c == '(') {
			curseur->lire(f, true);
		}
		else if (c == ')' && branche) {
			return;
		}
		else {
			throw CoupFormatException("caractère inattendu dans le fichier");
		}
	}
	if (branche) throw CoupFormatException("parenthèse non fermée dans le fichier");
}
