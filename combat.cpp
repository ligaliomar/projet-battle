#include "hero.h"
#include "guerrier.h"
#include "mage.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int combat(Hero* h1, Hero* h2) {
    // Vérifier que les héros sont valides
    if (!h1 || !h2) {
        std::cerr << "Erreur : un des héros est nul" << std::endl;
        return 0;
    }
    
    // Réinitialiser les PV des héros au début du combat
    h1->reinitialiserPV();
    h2->reinitialiserPV();
    
    std::cout << "=== Début du combat entre " << h1->getNom() 
              << " et " << h2->getNom() << " ===" << std::endl;
    
    // Déterminer qui commence en fonction de la vitesse
    Hero* attaquant;
    Hero* defenseur;
    
    // Le héros le plus rapide a plus de chances de commencer
    int chanceH1 = 50 + (h1->getVitesse() - h2->getVitesse());
    chanceH1 = (chanceH1 < 10) ? 10 : (chanceH1 > 90) ? 90 : chanceH1;
    
    int tirage = rand() % 100;
    if (tirage < chanceH1) {
        attaquant = h1;
        defenseur = h2;
    } else {
        attaquant = h2;
        defenseur = h1;
    }
    
    std::cout << attaquant->getNom() << " commence le combat !" << std::endl;
    
    int tour = 1;
    while (h1->getEstVivant() && h2->getEstVivant()) {
        std::cout << "--- Tour " << tour << " ---" << std::endl;
        
        // Effet début de tour pour l'attaquant
        attaquant->effetDebutTour();
        
        // Calcul et application des dégâts
        int degats = attaquant->calculerDegats(*defenseur);
        std::cout << attaquant->getNom() << " attaque " << defenseur->getNom() 
                  << " et inflige " << degats << " points de dégâts !" << std::endl;
        
        defenseur->perdrePV(degats);
        std::cout << defenseur->getNom() << " a maintenant " << defenseur->getPv() 
                  << " PV." << std::endl;
        
        // Effet fin de tour pour l'attaquant
        attaquant->effetFinTour();
        
        // Vérifier si le défenseur est vaincu
        if (defenseur->estVaincu()) {
            std::cout << defenseur->getNom() << " est vaincu !" << std::endl;
            break;
        }
        
        // Échanger les rôles pour le prochain tour
        Hero* temp = attaquant;
        attaquant = defenseur;
        defenseur = temp;
        
        tour++;
    }
    
    // Déterminer le vainqueur
    int vainqueur;
    if (h1->getEstVivant()) {
        std::cout << h1->getNom() << " remporte le combat !" << std::endl;
        vainqueur = 1;
    } else if (h2->getEstVivant()) {
        std::cout << h2->getNom() << " remporte le combat !" << std::endl;
        vainqueur = 2;
    } else {
        std::cout << "Match nul ! Les deux héros sont vaincus simultanément." << std::endl;
        vainqueur = 0;
    }
    
    std::cout << "=== Fin du combat ===" << std::endl;
    
    return vainqueur;
}