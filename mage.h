#ifndef MAGE_H
#define MAGE_H

#include "hero.h"

class Mage : public Hero {
public:
    // Constructeur
    Mage(const std::string& nom, int pv, int attaque, int defense, int vitesse);
    
    // Destructeur
    virtual ~Mage();
    
    // Méthodes virtuelles redéfinies
    virtual int getClasse() const override;
    virtual int calculerDegats(const Hero& cible) override;
    
    // Constantes pour la classe
    static const int CLASSE_ID = 2;
    static const double IGNORE_DEFENSE; // Ignore 30% de la défense ennemie
    static const double VARIATION_DEGATS_MIN; // Facteur minimum pour les dégâts variables
    static const double VARIATION_DEGATS_MAX; // Facteur maximum pour les dégâts variables
};

#endif // MAGE_H