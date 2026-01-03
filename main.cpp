#include <iostream>
#include <cstdlib>
#include <ctime>
#include "hero.h"
#include "guerrier.h"
#include "mage.h"
#include "combat.h"

int main() {
    // Initialiser la graine pour les nombres aléatoires
    srand(time(0));
    
    std::cout << "=== Test des classes de héros ===" << std::endl;
    
    // Création des héros
    Hero* guerrier1 = new Guerrier("Conan", 100, 80, 90, 60);
    Hero* mage1 = new Mage("Gandalf", 70, 100, 50, 80);
    
    // Afficher les statistiques des héros
    std::cout << "\n--- Statistiques des héros ---" << std::endl;
    guerrier1->afficherStats();
    std::cout << std::endl;
    mage1->afficherStats();
    std::cout << std::endl;
    
    // Test de la fonction de combat
    std::cout << "\n=== Début du test de combat ===" << std::endl;
    int resultat = combat(guerrier1, mage1);
    
    // Afficher le résultat
    if (resultat == 1) {
        std::cout << "\nLe guerrier a gagné le combat !" << std::endl;
    } else if (resultat == 2) {
        std::cout << "\nLe mage a gagné le combat !" << std::endl;
    } else {
        std::cout << "\nLe combat s'est terminé par un match nul !" << std::endl;
    }
    
    // Libérer la mémoire
    delete guerrier1;
    delete mage1;
    
    return 0;
}