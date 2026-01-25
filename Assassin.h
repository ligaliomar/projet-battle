#ifndef ASSASSIN_H
#define ASSASSIN_H

#include "hero.h"

/**
 * Héros spécialisé en attaques sournoises avec bonus au premier coup.
 *
 * Caractéristiques :
 * - Bonus premier coup : +50% dégâts au premier tour
 * - Vitesse très élevée (attaque en priorité)
 * - Attaques précises et meurtrières
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */
class Assassin : public Hero {
private:
    /**
     * Identifiant unique de l'Assassin
     */
    static const int CLASSE_ID = 4;
    
    /**
     * Bonus au premier coup (+50%)
     */
    static const int BONUS_PREMIER_COUP = 50;

public:
    /**
     * Constructeur de l'Assassin.
     *
     * nom : nom de l'assassin
     * pv : points de vie initiaux
     * attaque : valeur d'attaque
     * defense : valeur de défense
     * vitesse : valeur de vitesse
     */
    Assassin(const std::string& nom, int pv, int attaque, int defense, int vitesse);

    /**
     * Destructeur de l'Assassin.
     */
    virtual ~Assassin();
    
    /**
     * Retourne le nom de la classe.
     *
     * Retour : "Assassin"
     */
    virtual int getClasse() const override;
    
    /**
     * Calcule les dégâts avec bonus au premier tour (+50%).
     *
     * cible : référence au héros ennemi
     *
     * Retour : dégâts calculés, augmentés au premier coup
     */
    virtual int calculerDegats(const Hero& cible) const override;
    
    /**
     * Réduit les PV de l'Assassin.
     *
     * montant : montant des dégâts à appliquer
     */
    virtual void perdrePV(int montant) override;
};

#endif // ASSASSIN_H