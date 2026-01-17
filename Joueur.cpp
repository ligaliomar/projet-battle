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



