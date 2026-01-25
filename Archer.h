#ifndef ARCHER_H
#define ARCHER_H

#include "hero.h"

/**
 * Héros spécialisé en attaques de précision avec coup critique.
 *
 * Caractéristiques : 25% coup critique (x2), 15% esquive
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */
class Archer : public Hero {
private:
    static const int CLASSE_ID = 3;
    static const int CHANCE_CRITIQUE;
    static const int MULT_CRITIQUE;
        
public:
    /**
     * Constructeur de l'Archer.
     *
     * nom : nom du héros
     * pv : points de vie initiaux
     * attaque : valeur d'attaque
     * defense : valeur de défense
     * vitesse : valeur de vitesse
     */
    Archer(const std::string& nom, int pv, int attaque, int defense, int vitesse);

    /**
     * Destructeur de l'Archer.
     */
    virtual ~Archer();
    
    /**
     * Retourne le nom de la classe.
     *
     * Retour : "Archer"
     */
    virtual int getClasse() const override;
    
    /**
     * Calcule les dégâts avec 25% de chance de coup critique (x2).
     *
     * cible : référence au héros ennemi
     *
     * Retour : dégâts calculés, potentiellement doublés si critique
     */
    virtual int calculerDegats(const Hero& cible) const override;
    
    /**
     * Réduit les PV avec 15% de chance d'esquive.
     *
     * montant : montant des dégâts à appliquer
     */
    virtual void perdrePV(int montant) override;
};

#endif // ARCHER_H