#include "application.h"
#include <algorithm>
#include "requete.h"
#include "exceptions.h"

const Repertoire& Application::getRepertoire() const {
	if (repertoire == nullptr) throw RepertoireAbsentException();
	return *repertoire;
}

void Application::setRepertoire(const std::string& nom) {
	delete repertoire;
	repertoire = new Repertoire(nom + ".rep");
	repertoire->charger();
}

void Application::switchMode() {
	Mode* m;
	if (typeid(*mode) == typeid(Edition)) m = new Entrainement;
	else m = new Edition;
	delete mode;
	mode = m;
}

void Application::remonter(size_t nb_coups) {
	if (repertoire == nullptr) throw RepertoireAbsentException();
	repertoire->remonter(nb_coups);
}

void Application::sauvegarder() {
	if (repertoire == nullptr) throw RepertoireAbsentException();
	mode->sauvegarder(repertoire);
}

void Application::jouerCoup(Coup c) {
	if (repertoire == nullptr) throw RepertoireAbsentException();
	mode->jouerCoup(repertoire, c);
}

void Application::jouerMeilleurCoup() {
	if (repertoire == nullptr) throw RepertoireAbsentException();
	Coup c = repertoire->getPlateau().meilleurCoup();
	jouerCoup(c);
}

void Application::jouerCoupPopulaire() { // jouer le coup le plus populaire PAS ENCORE SAVED
	if (repertoire == nullptr) throw RepertoireAbsentException();
	std::vector<Coup> saved = repertoire->getCoupsSauvegardes();
	for (Coup c : repertoire->getPlateau().coupsPopulaires(saved.size() + 1, "1600,1800")) {
		if (std::find(saved.begin(), saved.end(), c) == saved.end()) {
			jouerCoup(c);
			return;
		}
	}
}

void Application::jouerCoupEnregistre(size_t num) {
	std::vector<Coup> suivants = getRepertoire().getCoupsSauvegardes();
	if (num < 1 || num > suivants.size()) throw IndiceHorsRepertoireException();
	jouerCoup(suivants[num - 1]);
}

void Application::ajouterCommentaire(const std::string& com) {
	repertoire->getCourant()->setCommentaire(com);
}
