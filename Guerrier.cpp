#include "guerrier.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Initialisation des constantes statiques
const double Guerrier::BONUS_DEGATS_FAIBLESSE = 1.2; // +20% dégâts
const double Guerrier::SEUIL_PV_FAIBLESSE = 0.3;     // 30% des PV max

Guerrier::Guerrier(const std::string& nom, int pv, int attaque, int defense, int vitesse)
    : Hero(nom, pv, attaque, defense, vitesse) {
    // La défense est la stat principale du guerrier
    // On pourrait augmenter la défense ici si nécessaire
}

Guerrier::~Guerrier() {
    // Destructeur
}

int Guerrier::getClasse() const {
    return CLASSE_ID;
}

int Guerrier::calculerDegats(const Hero& cible) {
    // Formule de base pour les dégâts : (AttaqueAttaquant / max(1, DéfenseCible))*facteur_aléatoire*bonus_classe
    double degatsBase = static_cast<double>(attaque) / std::max(1, cible.getDefense() / 10);
    
    // Facteur aléatoire entre 0.8 et 1.2 pour les dégâts constants
    double facteurAleatoire = 0.8 + (static_cast<double>(rand() % 40) / 100.0);
    
    // Bonus de dégâts si le guerrier a moins de 30% de ses PV
    double bonusFaiblesse = 1.0;
    if (pv < pvMax * SEUIL_PV_FAIBLESSE) {
        bonusFaiblesse = BONUS_DEGATS_FAIBLESSE;
    }
    
    int degatsFinaux = static_cast<int>(degatsBase * facteurAleatoire * bonusFaiblesse);
    
    // S'assurer qu'il y a au moins 5 points de dégât pour un combat plus dynamique
    return (degatsFinaux < 5) ? 5 : degatsFinaux;
}

void Guerrier::perdrePV(int montant) {
    // Le guerrier a une défense naturelle grâce à sa stat principale
    // On pourrait réduire légèrement les dégâts reçus ici
    int degatsReduits = static_cast<int>(montant * 0.9); // Réduction de 10%
    Hero::perdrePV(degatsReduits);
}