#ifndef COMBAT_H
#define COMBAT_H

#include "hero.h"
#include "Joueur.h"

/**
 * Fonctions permettant de gérer les combats
 * entre héros et entre équipes.
 */

/**
 * Simule un combat entre deux héros.
 *
 * Retour :
 * 1 si le premier héros gagne
 * 2 si le second héros gagne
 * 0 en cas d'égalité
 */
int combat(Hero* h1, Hero* h2);

/**
 * Simule un combat entre deux équipes de trois héros.
 *
 * Retour :
 * 1 si l'équipe du joueur 1 gagne
 * 2 si l'équipe du joueur 2 gagne
 * 0 en cas d'égalité
 */
int combatEquipes(Joueur& j1, Joueur& j2);

/**
 * Affiche une barre de vie en ASCII.
 *
 * pvActuels : points de vie actuels
 * pvMax     : points de vie maximum
 */
void afficherBarreVie(int pvActuels, int pvMax);

#endif // COMBAT_H
