#include <iostream>
#include "console.h"
#include "application.h"

int main() {
#ifdef INTERFACE_GRAPHIQUE
	return lancerGraphique();
#endif
	try {
		return lancerConsole();
	}
	catch (const std::exception& e) {
		std::cerr << "Erreur : " << e.what() << "\n";
		return 1;
	}
}
