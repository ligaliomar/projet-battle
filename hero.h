#ifndef HERO_H
#define HERO_H

#include <string>

/**
 * Classe abstraite représentant un héros du jeu.
 *
 * Cette classe définit les caractéristiques communes
 * à tous les héros : points de vie, attaque, défense,
 * vitesse et état (vivant ou vaincu).
 * Elle contient également les méthodes liées au combat.
 */
class Hero {
protected:
    std::string nom;
    int pv;
    int pvMax;
    int attaque;
    int defense;
    int vitesse;
    bool estVivant;
    // Effets de statut
    bool estSaignant;
    int toursSaignement;
    
    bool aBouclier;
    int toursBouclier;
    
    bool estBrule;
    int toursBrulure;
    // Objet Potion
    bool aPotion;


public:
    /**
     * Constructeur du héros.
     * Initialise les statistiques principales.
     */
    Hero(const std::string& nom, int pv, int attaque, int defense, int vitesse);

    /**
     * Destructeur virtuel nécessaire pour l'héritage.
     */
    virtual ~Hero();

    // ===== Accesseurs =====
    
    /**
     * Retourne le nom du héros.
     */
    std::string getNom() const;
    
    /**
     * Retourne les points de vie actuels.
     */
    int getPv() const;
    
    /**
     * Retourne les points de vie maximum.
     */
    int getPvMax() const;
    
    /**
     * Retourne la valeur d'attaque.
     */
    int getAttaque() const;
    
    /**
     * Retourne la valeur de défense.
     */
    int getDefense() const;
    
    /**
     * Retourne la valeur de vitesse.
     */
    int getVitesse() const;
    
    /**
     * Vérifie si le héros est vivant.
     *
     * Retour : true si vivant, false sinon
     */
    bool getEstVivant() const;

    /**
     * Modifie les points de vie du héros.
     *
     * nouveauPv : nouvelle valeur de PV
     */
    void setPv(int nouveauPv);
    
    /**
     * Modifie l'état du héros.
     *
     * vivant : true pour vivant, false pour mort
     */
    void setEstVivant(bool vivant);

    // ===== Méthodes de combat =====
    
    /**
     * Retourne le nom de la classe du héros.
     *
     * Retour : identifiant de la classe (Guerrier, Mage, Archer, Assassin)
     */
    virtual int getClasse() const = 0;

    /**
     * Calcule les dégâts infligés à une cible selon la classe et ses bonus.
     *
     * cible : référence au héros ennemi
     *
     * Retour : nombre de dégâts à infliger
     */
    virtual int calculerDegats(const Hero& cible) const;

    /**
     * Applique des dégâts au héros.
     *
     * montant : nombre de points de dégâts à soustraire
     */
    virtual void perdrePV(int montant);

    /**
     * Effet spécial exécuté au début du tour du héros.
     */
    virtual void effetDebutTour();
    
    /**
     * Effet spécial exécuté à la fin du tour du héros.
     */
    virtual void effetFinTour(); 
    
    /**
     * Utilise une potion pour restaurer 50 PV au héros.
     *
     * La potion ne peut être utilisée que si le héros en possède une
     * et que ses PV ne sont pas au maximum.
     * Une fois utilisée, la potion est consommée.
     */

    void utiliserPotion();
    
    /**
     * Applique l'effet de saignement au héros.
     *
     * tours : nombre de tours pendant lesquels le saignement est actif
     */
    virtual void appliquerSaignement(int tours);

    /**
     * Applique l'effet de bouclier au héros.
     *
     * tours : nombre de tours pendant lesquels le bouclier est actif
     */

    virtual void appliquerBouclier(int tours);

    /**
     * Applique l'effet de brûlure au héros.
     *
     * tours : nombre de tours pendant lesquels la brûlure est active
     */

    virtual void appliquerBrulure(int tours);

    // ===== Utilitaires =====
    
    /**
     * Affiche les statistiques du héros dans la console.
     */
    void afficherStats() const;
    
    /**
     * Vérifie si le héros est vaincu (PV <= 0).
     *
     * Retour : true si vaincu, false sinon
     */
    bool estVaincu() const;
    
    /**
     * Réinitialise les PV du héros à sa valeur maximum.
     */
    void reinitialiserPV();
};

#endif
