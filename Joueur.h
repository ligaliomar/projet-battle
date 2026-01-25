#ifndef JOUEUR_H
#define JOUEUR_H

#include "hero.h"
#include <string>

/**
 * Gestionnaire de l'équipe de héros pour un joueur.
 *
 * Gère : Réserve de 6 héros, sélection de 3 pour le combat, génération aléatoire
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */
class Joueur {
private:
    std::string nom;
    Hero* hero[6];
    Hero* equipe[3];
    int nbEquipe;

public:
    /**
     * Constructeur du Joueur.
     *
     * nom : nom du joueur
     */
    Joueur(const std::string& nom);
    
    /**
     * Destructeur qui libère la mémoire des héros alloués dynamiquement.
     */
    ~Joueur();
    
    /**
     * Retourne le nom du joueur.
     *
     * Retour : chaîne contenant le nom
     */
    std::string getNom() const;
    
    /**
     * Retourne un héros de la réserve à l'index spécifié.
     *
     * index : position du héros dans la réserve (0-5)
     *
     * Retour : pointeur vers le héros, nullptr si index invalide
     */
    Hero* getHero(int index) const;
    
    /**
     * Retourne un héros de l'équipe de combat à l'index spécifié.
     *
     * index : position du héros dans l'équipe (0-2)
     *
     * Retour : pointeur vers le héros, nullptr si index invalide
     */
    Hero* getEquipe(int index) const;
    
    /**
     * Retourne le nombre de héros dans l'équipe de combat.
     *
     * Retour : nombre entre 0 et 3
     */
    int getNbEquipe() const;
    
    /**
     * Ajoute un héros à la réserve.
     *
     * h : pointeur vers le héros à ajouter
     */
    void ajouterHero(Hero* h);
    
    /**
     * Sélectionne les 3 premiers héros de la réserve pour l'équipe de combat.
     */
    void selectionnerEquipe();
    
    /**
     * Permet au joueur de sélectionner 3 héros interactivement au clavier.
     */
    void selectionnerEquipeInteractive();
    
    /**
     * Génère aléatoirement 6 héros pour la réserve et en sélectionne 3 pour l'équipe.
     */
    void genererEquipeAleatoire();
};

#endif // JOUEUR_H