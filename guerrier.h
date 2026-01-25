#ifndef GUERRIER_H
#define GUERRIER_H

#include "hero.h"

/**
 * Héros spécialisé en combat rapproché avec haute défense.
 *
 * Bonus : +20% dégâts quand PV < 30% (Faiblesse transformée en force)
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */
class Guerrier : public Hero {
public:
    /**
     * Constructeur du Guerrier.
     *
     * nom : nom du héros
     * pv : points de vie initiaux
     * attaque : valeur d'attaque
     * defense : valeur de défense
     * vitesse : valeur de vitesse
     */
    Guerrier(const std::string& nom, int pv, int attaque, int defense, int vitesse);
    
    /**
     * Destructeur du Guerrier.
     */
    virtual ~Guerrier();
    
    /**
     * Retourne le nom de la classe.
     *
     * Retour : "Guerrier"
     */
    virtual int getClasse() const override;
    
    /**
     * Calcule les dégâts en tenant compte du bonus de faiblesse.
     * Si PV < 30%, les dégâts reçoivent un bonus de +20%.
     *
     * cible : référence au héros ennemi
     *
     * Retour : dégâts calculés
     */
    virtual int calculerDegats(const Hero& cible) const override;
    
    /**
     * Effet spécial au début du tour du Guerrier.
     */
    virtual void effetDebutTour() override;

    /**
     * Réduit les PV en tenant compte de la défense du Guerrier.
     *
     * montant : montant des dégâts à appliquer
     */
    virtual void perdrePV(int montant) override;
    
    static const int CLASSE_ID = 1;
    static const double BONUS_DEGATS_FAIBLESSE;
    static const double SEUIL_PV_FAIBLESSE;
};

#endif // GUERRIER_H