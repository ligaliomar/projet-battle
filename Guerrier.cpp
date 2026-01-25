/**
 * Implémentation de la classe Guerrier.
 *
 * Héros spécialisé en combat rapproché avec haute défense et bonus de dégâts
 * quand les points de vie sont faibles.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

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

int Guerrier::calculerDegats(const Hero& cible) const {
    // Réutilise la formule de base de Hero (division + aléatoire)
    int degats = Hero::calculerDegats(cible);
    
    // le bonus  +20% si PV < 30%
    if (pv < pvMax * SEUIL_PV_FAIBLESSE) {
        degats = static_cast<int>(degats * BONUS_DEGATS_FAIBLESSE);
    }
    return degats;
}
// ✨ NOUVEAU : Le Guerrier peut activer un bouclier en début de tour
void Guerrier::effetDebutTour() {
    // Gère saignement + brûlure
    Hero::effetDebutTour();
    
    // 20% de chance d'activer un bouclier si le Guerrier n'en a pas déjà un
    if (!aBouclier && rand() % 100 < 20) {
        appliquerBouclier(2); // Bouclier pour 2 tours
    }

}
void Guerrier::perdrePV(int montant) {
    // Le guerrier a une défense naturelle grâce à sa stat principale
    // On pourrait réduire légèrement les dégâts reçus ici
    int degatsReduits = static_cast<int>(montant * 0.9); // Réduction de 10%
    Hero::perdrePV(degatsReduits);
}