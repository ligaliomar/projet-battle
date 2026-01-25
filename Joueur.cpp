/**
 * Implémentation de la classe Joueur.
 *
 * Gère une équipe de héros : réserve de 6 héros et sélection de 3 pour le combat.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

#include "Joueur.h"
#include "GenererHero.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

// Constructeur
Joueur::Joueur(const std::string& nom) : nom(nom) {
    // Initialiser le tableau de héros à nullptr
    for (int i = 0; i < 6; ++i) {
        hero[i] = nullptr;
    }
    for (int i = 0; i < 3; ++i) {
        equipe[i] = nullptr;  // Initialiser aussi equipe
    }
}
// Destructeur
Joueur::~Joueur() {
    // Libérer la mémoire des héros
    for (int i = 0; i < 6; ++i) {
        delete hero[i];
    }
    for (int i = 0; i < 3; ++i) {
        equipe[i] = nullptr;  // Libérer aussi l'équipe
    }
}

// Méthodes
std::string Joueur::getNom() const {
    return nom;
}
Hero* Joueur::getHero(int index) const {
    if (index < 0 || index >= 6) {
        return nullptr; // Index invalide
    }
    return hero[index];
}
Hero* Joueur::getEquipe(int index) const {
    if (index < 0 || index >= 3) {
        return nullptr; // Index invalide
    }
    return equipe[index]; 
}



void Joueur::ajouterHero(Hero* h) {
    for (int i = 0; i < 6; ++i) {
        if (hero[i] == nullptr) { // nullptr indique une place libre
            hero[i] = h;
            return;
        }
    }
    std::cout << "Impossible d'ajouter le héros, l'équipe est pleine !" << std::endl;
}
void Joueur::selectionnerEquipe() { 
    nbEquipe = 0; // Réinitialiser le compteur de l'équipe   
    for (int i = 0; i < 6 && nbEquipe < 3; i++) {
        if (hero[i] != nullptr) { // Si la case contient un héros
                equipe[nbEquipe] = hero[i]; // L'ajouter à l'équipe
                nbEquipe++;  
        }
    }
}
int Joueur::getNbEquipe() const {
    return nbEquipe;                
}
void Joueur::genererEquipeAleatoire() {
    for (int i = 0; i < 6; ++i) {
        delete hero[i]; // Libérer la mémoire avant de générer un nouveau héros
        hero[i] = genererHeroAleatoire();
    }
}

void Joueur::selectionnerEquipeInteractive() {
    nbEquipe = 0;
    int herosChoisis = 0;
    
    std::cout << "\n>>> Selection de l'equipe de " << nom << " <<<" << std::endl;
    std::cout << "Selectionnez 3 heros parmi les 6 disponibles (entrez le numero 1-6):\n" << std::endl;
    
    // Afficher les 6 héros disponibles
    std::cout << "─────────────────────────────────────────────────────────────" << std::endl;
    for (int i = 0; i < 6; ++i) {
        if (hero[i] != nullptr) {
            std::string classe;
            switch(hero[i]->getClasse()) {
                case 1: classe = "Guerrier"; break;
                case 2: classe = "Mage"; break;
                case 3: classe = "Archer"; break;
                case 4: classe = "Assassin"; break;
                default: classe = "Inconnu"; break;
            }
            std::cout << "[" << (i + 1) << "] " << classe << " - " << hero[i]->getNom() 
                      << " (PV: " << hero[i]->getPvMax() << ")" << std::endl;
        }
    }
    std::cout << "─────────────────────────────────────────────────────────────\n" << std::endl;
    
    // Sélection de 3 héros
    while (herosChoisis < 3) {
        std::cout << "Heros " << (herosChoisis + 1) << "/3 - Numero du heros a choisir (1-6) : ";
        int choix;
        std::cin >> choix;
        std::cin.ignore(); // Nettoie le buffer après cin >>
        
        // Validation du choix
        if (choix < 1 || choix > 6) {
            std::cout << "❌ Numero invalide ! Entrez un numero entre 1 et 6." << std::endl;
            continue;
        }
        
        int index = choix - 1;
        
        // Vérifier que le héros n'est pas déjà choisi
        bool deja_choisi = false;
        for (int i = 0; i < herosChoisis; ++i) {
            if (equipe[i] == hero[index]) {
                deja_choisi = true;
                break;
            }
        }
        
        if (deja_choisi) {
            std::cout << "❌ Ce heros a deja ete choisi ! Selectionnez un autre." << std::endl;
            continue;
        }
        
        if (hero[index] != nullptr) {
            equipe[herosChoisis] = hero[index];
            std::cout << "✓ " << hero[index]->getNom() << " a ete ajoute a l'equipe !" << std::endl;
            herosChoisis++;
        } else {
            std::cout << "❌ Ce heros n'existe pas !" << std::endl;
        }
    }
    
    nbEquipe = 3;
    std::cout << "\n✓ Equipe finalisee avec succes !" << std::endl;
}



