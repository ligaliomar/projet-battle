#include "hero.h"
#include "guerrier.h"
#include "mage.h"
#include "archer.h"
#include "assassin.h"
#include "combat.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

/**
 * Implémentation des fonctions de combat.
 *
 * Gère les combats 1v1 et les combats d'équipe (3v3) avec affichage des résultats.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

// Fonction pour afficher une barre de vie ASCII
void afficherBarreVie(int pvActuels, int pvMax) {
    int longueur = 40;
    // On s'assure que les PV ne sont pas négatifs pour le calcul
    int pvCalcul = (pvActuels < 0) ? 0 : pvActuels;
    int rempli = (pvCalcul * longueur) / pvMax;
    
    for (int i = 0; i < longueur; i++) {
        if (i < rempli) std::cout << "█";
        else std::cout << "░";
    }
    std::cout << "  " << pvActuels << "/" << pvMax;
}

int combat(Hero* h1, Hero* h2) {
    if (!h1 || !h2) return 0;

    // --- EN-TÊTE DU DUEL ---
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║              ⚔️  DÉBUT DU DUEL ÉPIQUE  ⚔️               ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << "      " << h1->getNom() << "  VS  " << h2->getNom() << "\n" << std::endl;

    Hero *attaquant, *defenseur;
    int chanceH1 = 50 + (h1->getVitesse() - h2->getVitesse());
    chanceH1 = (chanceH1 < 10) ? 10 : (chanceH1 > 90) ? 90 : chanceH1;

    if ((rand() % 100) < chanceH1) {
        attaquant = h1; defenseur = h2;
    } else {
        attaquant = h2; defenseur = h1;
    }

    std::cout << "   ➔ " << attaquant->getNom() << " prend l'initiative !\n" << std::endl;

    int tour = 1;
    while (h1->getEstVivant() && h2->getEstVivant()) {
        // --- AFFICHAGE DU TOUR ---
        std::cout << "  ╭─────────────────── TOUR " << std::setw(2) << tour << " ───────────────────╮" << std::endl;

        attaquant->effetDebutTour();
         // --- JOURNAL DÉTAILLÉ ---
        std::cout << "\n    📊 DÉTAILS DE L'ATTAQUE :" << std::endl;
        std::cout << "    ├─ Attaquant : " << attaquant->getNom() << std::endl;
        std::cout << "    ├─ Défenseur : " << defenseur->getNom() << std::endl;
        std::cout << "    ├─ Attaque base : " << attaquant->getAttaque() << std::endl;
        std::cout << "    ├─ Défense adverse : " << defenseur->getDefense() << std::endl;
        
        int pvAvant = defenseur->getPv();

        int degats = attaquant->calculerDegats(*defenseur);
         std::cout << "    └─ Dégâts calculés : " << degats << "\n" << std::endl;
        std::cout << "    ⚡ " << attaquant->getNom() << " attaque !" << std::endl;
        std::cout << "    💥 Dégâts infligés : " << degats << std::endl;

        defenseur->perdrePV(degats);
        int pvApres = defenseur->getPv();
        // --- ÉTAT APRÈS L'ATTAQUE ---
        std::cout << "\n    📉 ÉTAT DU DÉFENSEUR :" << std::endl;
        std::cout << "    ├─ PV avant : " << pvAvant << std::endl;
        std::cout << "    ├─ PV après : " << pvApres << std::endl;
        std::cout << "    └─ PV perdus : -" << (pvAvant - pvApres) << std::endl;

        // --- BARRE DE VIE DYNAMIQUE ---
        std::cout << "    " << std::left << std::setw(15) << defenseur->getNom() << " : ";
        afficherBarreVie(defenseur->getPv(), defenseur->getPvMax());
        std::cout << std::endl;

        attaquant->effetFinTour();

        if (defenseur->estVaincu()) {
            std::cout << "    💀 " << defenseur->getNom() << " est KO !" << std::endl;
            std::cout << "  ╰──────────────────────────────────────────────╯" << std::endl;
            break;
        }

        std::cout << "  ╰──────────────────────────────────────────────╯" << std::endl;

        // Échange des rôles
        Hero* temp = attaquant;
        attaquant = defenseur;
        defenseur = temp;
        tour++;
    }

    // --- RÉSULTAT ---
    Hero* gagnant = h1->getEstVivant() ? h1 : h2;
    std::cout << "\n  🏆 VICTOIRE : " << gagnant->getNom() << " ! 🏆\n" << std::endl;

    int vainqueur = (h1->getEstVivant()) ? 1 : (h2->getEstVivant() ? 2 : 0);
    if (vainqueur != 0) gagnant->reinitialiserPV();

    return vainqueur;
}

int combatEquipes(Joueur& j1, Joueur& j2){
    std::cout << "=== Début du combat entre les équipes de " << j1.getNom() 
              << " et " << j2.getNom() << " ===" << std::endl;
            
    int nbHeros1 = j1.getNbEquipe();
    int nbHeros2 = j2.getNbEquipe();          

    int index1 = 0;
    int index2 = 0; 
    // Tant qu'il reste des héros dans les deux equipes
    while (index1 <nbHeros1 && index2 < nbHeros2) {
        Hero* h1 = j1.getEquipe(index1);
        Hero* h2 = j2.getEquipe(index2);
        
        std::cout << "\nNouveau combat entre " << h1->getNom() 
                  << " (equipe " << j1.getNom() << ") et " << h2->getNom() 
                  << " (equipe " << j2.getNom() << ")" << std::endl;
        int resultat = combat(h1, h2);
        
        if (resultat == 1) {
            std::cout << h1->getNom() << " de l'équipe " << j1.getNom() << " gagne le duel !" << std::endl;
            h1->reinitialiserPV(); // le gagnant récupère ses PV
            index2++; // le perdant est éliminé pour ce duel en passant au suivant
        } else if (resultat == 2) {
            std::cout << h2->getNom() << " de l'équipe " << j2.getNom() << " gagne le duel !" << std::endl;
            h2->reinitialiserPV(); // le gagnant récupère ses PV
            index1++; // le perdant est éliminé pour ce duel en passant au suivant
        } else {
            std::cout << "Match nul entre " << h1->getNom() << " et " << h2->getNom() << " !" << std::endl;
            index1++;
            index2++; // Match nul, les deux héros sont vaincus
        }
    }

    // Déterminer l'équipe gagnante
    if (index1 < nbHeros1) {
        std::cout << "\nL'équipe de " << j1.getNom() << " remporte le combat d'équipe !" << std::endl;
        return 1; // Équipe 1 gagne
    } else if (index2 < nbHeros2) {
        std::cout << "\nL'équipe de " << j2.getNom() << " remporte le combat d'équipe !" << std::endl;
        return 2; // Équipe 2 gagne
    } else {
        std::cout << "\nLe combat d'équipe se termine par un match nul !" << std::endl;
        return 0; // Match nul
}

}
