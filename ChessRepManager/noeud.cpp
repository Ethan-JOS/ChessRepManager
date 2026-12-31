#include "noeud.h"
#include <iostream>
#include <memory>
#include <vector>
#include "coup.h"
#include "exceptions.h"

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

std::vector<Coup> Noeud::getCoupsSauvegardes() const {
	std::vector<Coup> coups;
	for (const auto& enfant : enfants) {
		if (enfant->sauvegarde) coups.push_back(enfant->coup);
	}
	return coups;
}

void Noeud::setSauvegarde() {
	sauvegarde = true;
	for (auto& enfant : enfants) enfant->setSauvegarde();
}


void Noeud::ecrire(std::ostream& f) const {
	if(enfants.empty()) return;

	for (int i = 0; i < enfants.size() - 1; i++) {
		f << "( " << enfants[i].get()->getCoup() << '"' << enfants[i].get()->getCommentaire() << '"';
		enfants[i].get()->ecrire(f);
		f << ')';
	}
	f << ' ' << enfants.back().get()->getCoup() << '"' << enfants.back().get()->getCommentaire() << '"';
	enfants.back().get()->ecrire(f);
}

void Noeud::lire(std::istream& f, bool branche) {
	Noeud* curseur = this;
	char c;
	while (f.get(c)) {
		if (c == ' ') {
			std::string uci(4, '\0');
			if (!f.read(uci.data(), 4)) throw FichierFormatException("coup incomplet");
			curseur = &curseur->ajouterEnfant(Coup(uci));
			f.get(c); // récupère le premier "
			f.get(c);
			std::string com;
			while (c != '"') {
				com += c;
				if (!f.get(c)) throw FichierFormatException("commentaire non fermé");
			}
			curseur->setCommentaire(com);
		}
		else if (c == '(') {
			curseur->lire(f, true);
		}
		else if (c == ')' && branche) {
			return;
		}
		else {
			throw FichierFormatException("caractère inattendu");
		}
	}
	if (branche) throw FichierFormatException("parenthèse non fermée");
}
