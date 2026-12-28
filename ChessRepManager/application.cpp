#include "application.h"
#include <algorithm>
#include "requete.h"
#include "exceptions.h"

const Repertoire& Application::getRepertoire() const {
	if (repCourant == nullptr) throw RepertoireAbsentException();
	return *repCourant;
}

void Application::setRep(const std::string& nom) {
	const std::string nomRep = nom + ".rep";
	auto [it, nouveau] = reps.try_emplace(nomRep, Repertoire(nomRep));
	repCourant = &(it->second);
	if (nouveau) repCourant->charger();
}

void Application::switchMode() {
	Mode* m;
	if (typeid(*mode) == typeid(Edition)) m = new Entrainement;
	else m = new Edition;
	delete mode;
	mode = m;
}

void Application::remonter(size_t nb_coups) {
	if (repCourant == nullptr) throw RepertoireAbsentException();
	repCourant->remonter(nb_coups);
}

void Application::sauvegarder() {
	if (repCourant == nullptr) throw RepertoireAbsentException();
	mode->sauvegarder(repCourant);
}

void Application::jouerCoup(Coup c) {
	if (repCourant == nullptr) throw RepertoireAbsentException();
	mode->jouerCoup(repCourant, c);
}

void Application::jouerMeilleurCoup() {
	if (repCourant == nullptr) throw RepertoireAbsentException();
	Coup c = repCourant->getPlateau().meilleurCoup();
	jouerCoup(c);
}

void Application::jouerCoupPopulaire() { // jouer le coup le plus populaire PAS ENCORE SAVED
	if (repCourant == nullptr) throw RepertoireAbsentException();
	std::vector<Coup> saved = repCourant->getCoupsSuivants();
	for (Coup c : repCourant->getPlateau().coupsPopulaires(saved.size() + 1, "1600,1800")) {
		if (std::find(saved.begin(), saved.end(), c) == saved.end()) {
			jouerCoup(c);
			return;
		}
	}
}

void Application::jouerCoupEnregistre(size_t num) {
	std::vector<Coup> suivants = getRepertoire().getCoupsSuivants();
	if (num < 1 || num > suivants.size()) throw IndiceHorsRepertoireException();
	jouerCoup(suivants[num - 1]);
}