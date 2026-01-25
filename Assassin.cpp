/**
 * Implémentation de la classe Assassin.
 *
 * Héros spécialisé en attaques sournoises avec bonus au premier coup.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

#include "assassin.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

// Initialisation de l'ID de classe (si tu ne l'as pas fait dans le .h)
// On considère l'ID 4 pour l'Assassin
Assassin::Assassin(const std::string& nom, int pv, int attaque, int defense, int vitesse)
    : Hero(nom, pv, attaque, defense, vitesse) {
        // Vitesse est la stat principale de l'Assassin
}

Assassin::~Assassin() {
}

int Assassin::getClasse() const {
    return 4; // ID unique pour l'Assassin
}

int Assassin::calculerDegats(const Hero& cible) const {
    // 1. On utilise la formule de base de Hero
    int degats = Hero::calculerDegats(cible);
    
    // 2. Bonus Spécial Assassin : Attaque Surprise
    // Si la cible a encore tous ses PV, on multiplie les dégâts
    if (cible.getPv() == cible.getPvMax()) {
        degats = static_cast<int>(degats * 1.5);
        std::cout << "L'Assassin " << getNom() << " lance une Attaque Surprise (+50%) !" << std::endl;
    }
    
    return degats;
}

void Assassin::perdrePV(int montant) {
   // L'Assassin a une chance d'esquiver l'attaque 
    double chanceEsquive = 15.0 + (getVitesse() / 10.0); 
    
    int tirage = rand() % 100;
    if (tirage < chanceEsquive) {
        std::cout << " L'Assassin " << getNom() << " s'est volatilisé dans l'ombre (Esquive) !" << std::endl;
        return; // Aucun dégât reçu
    } else {
        Hero::perdrePV(montant);
    }
}