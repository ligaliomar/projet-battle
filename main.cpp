#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "hero.h"
#include "guerrier.h"
#include "mage.h"
#include "Archer.h"
#include "Joueur.h"
#include "combat.h"
#include "GenererHero.h"
#include "Assassin.h"
#ifdef _WIN32
#include <windows.h>
#endif


// Fonction pour afficher les stats d'un héros
void afficherStatsHero(Hero* h, int numero) {
    // 1. On détermine le symbole selon la classe
    std::string symbole;
    switch(h->getClasse()) {
        case 1: symbole = " GUERRIER"; break;
        case 2: symbole = " MAGE"; break;
        case 3: symbole = " ARCHER"; break;
        case 4: symbole = " ASSASSIN"; break;
        default: symbole = " INCONNU"; break;
    }
    
    // 2. Paramètres pour le style des barres
    const int ECHELLE_MAX = 120; // La valeur max pour le calcul (ex: 120 PV)
    const int LARGEUR_VISUELLE = 25; // Longueur de la barre à l'écran

    // Lambda pour générer le style segmenté (plus "stylé" qu'une ligne pleine)
    auto genererBarreStyle = [&](int valeur) {
        int nbSegments = (valeur * LARGEUR_VISUELLE) / ECHELLE_MAX;
        if (nbSegments < 1 && valeur > 0) nbSegments = 1;
        
        std::string barre = "";
        for (int i = 0; i < nbSegments; i++) {
            barre += "▓"; // Caractère texturé pour le style
        }
        return barre;
    };

    // 3. Affichage avec alignement propre
    std::cout << "─────────────────────────────────────────────────────────────────────────────" << std::endl;
    std::cout << "[" << numero << "] " << symbole << " - " << h->getNom() << std::endl;
    std::cout << "─────────────────────────────────────────────────────────────────────────────" << std::endl;

    // Utilisation de std::setw(3) pour aligner les chiffres (ex: 96 et 115 seront alignés)
    std::cout << "    PV       : " << std::setw(3) << h->getPv()      << "  " << genererBarreStyle(h->getPv()) << "\n"<< std::endl;
    std::cout << "    Attaque  : " << std::setw(3) << h->getAttaque() << "  " << genererBarreStyle(h->getAttaque()) << "\n"<< std::endl;
    std::cout << "    Défense  : " << std::setw(3) << h->getDefense() << "  " << genererBarreStyle(h->getDefense()) << "\n"<< std::endl;
    std::cout << "    Vitesse  : " << std::setw(3) << h->getVitesse() << "  " << genererBarreStyle(h->getVitesse()) << "\n"<< std::endl;
    
    // 4. Affichage de la spécialité selon la classe
    std::cout << "    Spécial  : ";
    if (h->getClasse() == 1) std::cout << "+20% dégâts si PV < 30%";
    else if (h->getClasse() == 2) std::cout << "Ignore 30% de la défense ennemie";
    else if (h->getClasse() == 3) std::cout << "Coup critique (×2) - Esquive";
    else if (h->getClasse() == 4) std::cout << "Attaque Surprise (+50%) - Esquive";
    std::cout << "\n─────────────────────────────────────────────────────────────────────────────" << std::endl;
}
// Fonction pour afficher une ligne de séparation
void separateur() {
    std::cout << "============================================================" << std::endl;
}

// Fonction pour pause
void pause() {
    std::cout << "\nAppuyez sur Entree pour continuer...";
    std::cin.ignore();
    std::cin.get();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand(time(0));

    int choixPrincipal = 0;
    while (true) {
        separateur();
        std::cout << "                         DUNGEON AUTO-BATTLE  " << std::endl;
        separateur();
        std::cout << "                    Un combat épique vous attend !\n" << std::endl;
        std::cout << "                        [1] Nouvelle Partie" << std::endl;
        std::cout << "                        [2] Mode Tournoi " << std::endl;
        std::cout << "                        [3] Quitter\n" << std::endl;
        std::cout << "Votre choix : ";
        std::cin >> choixPrincipal;
        std::cin.ignore(); // Nettoie le buffer après le cin

        if (choixPrincipal == 1) {
            // Saisie des noms des joueurs
            std::string nomJoueur1, nomJoueur2;
            
            std::cout << ">>> JOUEUR 1 <<<" << std::endl;
            std::cout << "Entrez votre nom : ";
            std::getline(std::cin, nomJoueur1);
           
            
            std::cout << "\n>>> JOUEUR 2 <<<" << std::endl;
            std::cout << "Entrez votre nom : ";
            std::getline(std::cin, nomJoueur2);
            
            
            // Créer les joueurs
            Joueur joueur1(nomJoueur1);
            Joueur joueur2(nomJoueur2);
            
            // Génération des équipes
            std::cout << "\n";
            separateur();
            std::cout << "                  GENERATION DES EQUIPES" << std::endl;
            separateur();
            
            std::cout << "\nGeneration de l'equipe de " << nomJoueur1 << "..." << std::endl;
            joueur1.genererEquipeAleatoire();
            
            std::cout << "Generation de l'equipe de " << nomJoueur2 << "..." << std::endl;
            joueur2.genererEquipeAleatoire();
            
            std::cout << "\n✓ Equipes generees avec succes !\n" << std::endl;
            pause();
            
            // Sélection interactive des équipes
            joueur1.selectionnerEquipeInteractive();
            pause();
            
            joueur2.selectionnerEquipeInteractive();
            pause();
            
            std::cout << "\n✓ Equipes generees avec succes !\n" << std::endl;
            
            // Afficher l'équipe du joueur 1
            separateur();
            std::cout << "             EQUIPE DE " << nomJoueur1 << " @" << std::endl;
            separateur();
            std::cout << std::endl;
            
            for (int i = 0; i < joueur1.getNbEquipe(); i++) {
                afficherStatsHero(joueur1.getEquipe(i), i + 1);
                std::cout << std::endl;
            }
            
            pause();
            
            // Afficher l'équipe du joueur 2
            std::cout << "\n";
            separateur();
            std::cout << "             EQUIPE DE " << nomJoueur2 << " µ" << std::endl;
            separateur();
            std::cout << std::endl;
            
            for (int i = 0; i < joueur2.getNbEquipe(); i++) {
                afficherStatsHero(joueur2.getEquipe(i), i + 1);
                std::cout << std::endl;
            }
            
            pause();
            
            // Début du combat
            std::cout << "\n";
            separateur();
            std::cout << "                QUE LE COMBAT COMMENCE !  " << std::endl;
            separateur();
            std::cout << "\n                " << nomJoueur1 << "  VS  " << nomJoueur2 << "\n" << std::endl;
            
            pause();
            
            // Combat des équipes
            int resultat = combatEquipes(joueur1, joueur2);
            
            // Affichage du résultat final
            std::cout << "\n";
            separateur();
            std::cout << "                     RESULTAT FINAL  " << std::endl;
            separateur();
            std::cout << "\n                " << nomJoueur1 << "  VS  " << nomJoueur2 << "\n" << std::endl;
            
            std::cout << "─────────────────────────────────────────────────────────" << std::endl;
            std::cout << "    Equipe de " << nomJoueur1;
            int espacesJ1 = 30 - nomJoueur1.length();
            for (int i = 0; i < espacesJ1; i++) std::cout << " ";
            std::cout << "Equipe de " << nomJoueur2 << std::endl;
            std::cout << "─────────────────────────────────────────────────────────" << std::endl;
            
            // Afficher le statut de chaque héros
            for (int i = 0; i < 3; i++) {
                Hero* h1 = joueur1.getEquipe(i);
                Hero* h2 = joueur2.getEquipe(i);
                
                // Héros de joueur1
                if (h1->getEstVivant()) {
                    std::cout << "    ✓ " << h1->getNom();
                } else {
                    std::cout << "    ✗ " << h1->getNom();
                }
                
                // Espacement
                int espaces = 35 - h1->getNom().length();
                for (int j = 0; j < espaces; j++) std::cout << " ";
                
                // Héros de joueur2
                if (h2->getEstVivant()) {
                    std::cout << "✓ " << h2->getNom() << std::endl;
                } else {
                    std::cout << "✗ " << h2->getNom() << std::endl;
                }
            }
            
            std::cout << "─────────────────────────────────────────────────────────" << std::endl;
            
            // Compter les survivants
            int survivantsJ1 = 0, survivantsJ2 = 0;
            for (int i = 0; i < joueur1.getNbEquipe(); i++) {
                if (joueur1.getEquipe(i)->getEstVivant()) survivantsJ1++;
            }
            for (int i = 0; i < joueur2.getNbEquipe(); i++) {
                if (joueur2.getEquipe(i)->getEstVivant()) survivantsJ2++;
            }
            
            std::cout << "    " << survivantsJ1 << " heros survivant(s)";
            int espacesStats = 25;
            for (int i = 0; i < espacesStats; i++) std::cout << " ";
            std::cout << survivantsJ2 << " heros survivant(s)" << std::endl;
            std::cout << "─────────────────────────────────────────────────────────" << std::endl;
            
            // Annonce du vainqueur
            std::cout << "\n";
            if (resultat == 1) {
                std::cout << "          ###  " << nomJoueur1 << " REMPORTE LA VICTOIRE !  ###" << std::endl;
                std::cout << "\n" << nomJoueur2 << " n'a plus de heros en vie !" << std::endl;
            } else if (resultat == 2) {
                std::cout << "    ###        " << nomJoueur2 << " REMPORTE LA VICTOIRE !  ###" << std::endl;
                std::cout << "\n" << nomJoueur1 << " n'a plus de heros en vie !" << std::endl;
            } else {
                std::cout << "              ~~~~       MATCH NUL !  ~~~~" << std::endl;
            }
            
            std::cout << "\n";
            separateur();
            std::cout << "\n     Merci d'avoir joue ! A bientot dans l'arene ! \n" << std::endl;
            separateur();
        }
        else if (choixPrincipal == 2) {
            // Mode tournoi
            separateur();
            std::cout << "        ========     MODE TOURNOI  ========" << std::endl;
            separateur();

            int nbJoueurs;
            do {
                std::cout << "\nCombien de joueurs participent ? (3 ou 4) : ";
                std::cin >> nbJoueurs;
            } while (nbJoueurs < 3 || nbJoueurs > 4);
            std::cin.ignore(); // Nettoyer le buffer
            std::vector<Joueur*> participants;

            // Initialisation des joueurs
            for (int i = 0; i < nbJoueurs; i++) {
                std::string nom;
                std::cout << "Nom du Joueur " << (i + 1) << " : ";
                std::getline(std::cin, nom);
                
                Joueur* j = new Joueur(nom);
                j->genererEquipeAleatoire();
                j->selectionnerEquipeInteractive();
                participants.push_back(j);
            }

            Joueur* grandChampion = nullptr;

            // Logique de l'arbre de tournoi
            if (nbJoueurs == 4) {
                // Demi-finale 1
                std::cout << "\n        ========     DEMI-FINALE 1  ========" << std::endl;
                Joueur* g1 = nullptr;
                int resultat1 = combatEquipes(*participants[0], *participants[1]);
                g1 = (resultat1 == 1) ? participants[0] : participants[1];
                
                // Demi-finale 2
                std::cout << "\n        ========     DEMI-FINALE 2  ========" << std::endl;
                Joueur* g2 = nullptr;
                int resultat2 = combatEquipes(*participants[2], *participants[3]);
                g2 = (resultat2 == 1) ? participants[2] : participants[3];
                
                // Finale
                std::cout << "\n        ========     GRANDE FINALE  ========" << std::endl;
                int resultatFinal = combatEquipes(*g1, *g2);
                grandChampion = (resultatFinal == 1) ? g1 : g2;
            } 
            else if (nbJoueurs == 3) {
                // Mode "King of the Hill"
                std::cout << "\n        ========     DEMI-FINALE  ========" << std::endl;
                Joueur* g1 = nullptr;
                int resultat1 = combatEquipes(*participants[0], *participants[1]);
                g1 = (resultat1 == 1) ? participants[0] : participants[1];
                
                std::cout << "\nLe dernier challenger " << participants[2]->getNom() << " entre en lice !" << std::endl;
                std::cout << "\n        ========     FINALE  ========" << std::endl;
                int resultatFinal = combatEquipes(*g1, *participants[2]);
                grandChampion = (resultatFinal == 1) ? g1 : participants[2];
            }

            // Cérémonie de victoire
            separateur();
            std::cout << "        ========     CHAMPION ULTIME : " << grandChampion->getNom() << "  ========" << std::endl;
            separateur();

            // Nettoyage mémoire
            for (Joueur* j : participants) delete j;
            pause();
        }
        else if (choixPrincipal == 3) {
            break;
        }
        else {
            std::cout << "\nChoix invalide. Veuillez réessayer.\n" << std::endl;
        }
    }

    std::cout << "  ~~~~~~  Au revoir et à bientôt dans l'arène !  ~~~~~~" << std::endl;
    return 0;
}
