#include "hero.h"
#include "guerrier.h"
#include "mage.h"
#include "archer.h"
#include "combat.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int combat(Hero* h1, Hero* h2) {
    // Vérifier que les héros sont valides
    if (!h1 || !h2) {
        std::cerr << "Erreur : un des héros est nul" << std::endl;
        return 0;
    }
    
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
                  << " et inflige " << degats << " points de degats !" << std::endl;
        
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
        std::cout << "Match nul ! Les deux heros sont vaincus simultanement." << std::endl;
        vainqueur = 0;
    }
    
    std::cout << "=== Fin du combat ===" << std::endl;

    if (vainqueur == 1) {
        h1->reinitialiserPV();  // Seulement le gagnant
    } else if (vainqueur == 2) {
        h2->reinitialiserPV();  
    }
    
    return vainqueur;
}

int combatEquipes(Joueur& j1, Joueur& j2){
    std::cout << "=== Début du combat entre les équipes de " << j1.getNom() 
              << " et " << j2.getNom() << " ===" << std::endl;
            
    int nbHeros1 = j1.getNbEquipe();
    int nbHeros2 = j2.getNbEquipe();          

    int index1 = 0;
    int index2 = 0; 
    // Tant qu'il reste des héros dans les deux equipes
    while (index1 <nbHeros1 && index2 < nbHeros2) {
        Hero* h1 = j1.getEquipe(index1);
        Hero* h2 = j2.getEquipe(index2);
        
        std::cout << "\nNouveau combat entre " << h1->getNom() 
                  << " (equipe " << j1.getNom() << ") et " << h2->getNom() 
                  << " (equipe " << j2.getNom() << ")" << std::endl;
        int resultat = combat(h1, h2);
        
        if (resultat == 1) {
            std::cout << h1->getNom() << " de l'équipe " << j1.getNom() << " gagne le duel !" << std::endl;
            h1->reinitialiserPV(); // le gagnant récupère ses PV
            index2++; // le perdant est éliminé pour ce duel en passant au suivant
        } else if (resultat == 2) {
            std::cout << h2->getNom() << " de l'équipe " << j2.getNom() << " gagne le duel !" << std::endl;
            h2->reinitialiserPV(); // le gagnant récupère ses PV
            index1++; // le perdant est éliminé pour ce duel en passant au suivant
        } else {
            std::cout << "Match nul entre " << h1->getNom() << " et " << h2->getNom() << " !" << std::endl;
            index1++;
            index2++; // Match nul, les deux héros sont vaincus
        }
    }

    // Déterminer l'équipe gagnante
    if (index1 < nbHeros1) {
        std::cout << "\nL'équipe de " << j1.getNom() << " remporte le combat d'équipe !" << std::endl;
        return 1; // Équipe 1 gagne
    } else if (index2 < nbHeros2) {
        std::cout << "\nL'équipe de " << j2.getNom() << " remporte le combat d'équipe !" << std::endl;
        return 2; // Équipe 2 gagne
    } else {
        std::cout << "\nLe combat d'équipe se termine par un match nul !" << std::endl;
        return 0; // Match nul
}
}