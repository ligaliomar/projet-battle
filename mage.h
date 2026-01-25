#ifndef MAGE_H
#define MAGE_H

#include "hero.h"

/**
 * Héros spécialisé en magie ignorant 30% de la défense ennemie.
 *
 * Caractéristiques : Dégâts variables (0.8x à 1.2x), excellente attaque magique
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */
class Mage : public Hero {
public:
    /**
     * Constructeur du Mage.
     *
     * nom : nom du héros
     * pv : points de vie initiaux
     * attaque : valeur d'attaque magique
     * defense : valeur de défense
     * vitesse : valeur de vitesse
     */
    Mage(const std::string& nom, int pv, int attaque, int defense, int vitesse);
    
    /**
     * Destructeur du Mage.
     */
    virtual ~Mage();
    
    /**
     * Retourne le nom de la classe.
     *
     * Retour : "Mage"
     */
    virtual int getClasse() const override;
    
    /**
     * Calcule les dégâts en ignorant 30% de la défense ennemie.
     * Les dégâts ont également une variation aléatoire (0.8x à 1.2x).
     *
     * cible : référence au héros ennemi
     *
     * Retour : dégâts calculés après ignorance de défense et variation
     */
    virtual int calculerDegats(const Hero& cible) const override;
    
    static const int CLASSE_ID = 2;
    static const double IGNORE_DEFENSE;
    static const double VARIATION_DEGATS_MIN;
    static const double VARIATION_DEGATS_MAX;
};

#endif // MAGE_H