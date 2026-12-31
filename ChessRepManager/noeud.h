#pragma once
#include <memory>
#include <vector>
#include "coup.h"

class Noeud {
	Coup coup;
	Noeud* parent = nullptr;
	std::vector<std::unique_ptr<Noeud>> enfants;
	std::string commentaire;
	bool sauvegarde = false;
public:
	Noeud() = default;
	Noeud(const Coup& c, Noeud* p) : coup(c), parent(p) {}

	Noeud(const Noeud&) = delete;
	Noeud& operator=(const Noeud&) = delete;

	const Coup& getCoup() const { return coup; }
	Noeud* getParent() const { return parent; }

	
	Noeud& ajouterEnfant(const Coup& c);
	std::vector<Coup> getCoupsSuivants() const;
	std::vector<Coup> getCoupsSauvegardes() const;
	void setSauvegarde();

	void setCommentaire(const std::string& texte) { commentaire = texte; };
	std::string& getCommentaire() {return commentaire;}

	void ecrire(std::ostream& f) const;
	void lire(std::istream& f, bool branche = false);
};
