#include <iostream>
#include <sstream>
#include "console.h"
#include "partie.h"
#include "coup.h"
#include "requete.h"
using namespace std;

int main()
{
	initConsole();
    Partie partie;
    std::string message;
    std::string entree;
    
    while (true) {
        effacerEcran();
        cout << partie;
        if (!message.empty()) cout << message << "\n";
        cout << "Votre coup (e pour quitter) : ";

        if (!std::getline(std::cin, entree) || entree == "e") break;
        

        if (entree == "rem") {
            partie.remonter(1);
            entree = "hist";
        }

        if (entree == "hist") {
            std::stringstream f;
            f << partie.getHistorique();
            message = f.str();
            continue;
        }

        message.clear();
        try {
            partie.jouerCoup(entree);
            try
            {
                partie.jouerCoup(coupLePlusJoue(partie, "1600,1800"));
            }
            catch (const std::exception& e)
            {
                message = e.what();
            }
        }
        catch (const std::exception& e) {
            message = e.what();
        }
    }
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
