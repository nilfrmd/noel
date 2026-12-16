/**
 * \file defines.h
 * \brief Fichier de déclaration des constantes du jeu.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#ifndef DEFINES_H
#define DEFINES_H

#include <QString>

#define VERSION "1.0"

// Dossier où se trouvent les images et la feuille de style,
// vu depuis le dossier de build (là où l'exécutable est lancé).

// pour qt6 (dossier de build placé DANS le projet : TPNoel/build/xxx/)
//#define APPLICATION_DIR "../../"

// pour qt5 (dossier de build placé À CÔTÉ du projet : build-TPNoel-xxx/)
#define APPLICATION_DIR "../TPNoel/"

// ---------------------------------------------------------------
// Constantes du jeu (cahier des charges)
// ---------------------------------------------------------------

/** \brief Nombre de colonnes de la grille. */
const int NB_COLONNES = 15;

/** \brief Nombre de lignes de la grille. */
const int NB_LIGNES = 10;

/** \brief Taille d'une case en pixels (les images font 48 x 48). */
const int TAILLE_CASE = 48;

/** \brief Nombre de cadeaux du niveau 1 (le nombre dépend du niveau, voir Niveau). */
const int NB_CADEAUX = 9;

/** \brief Nombre maximum de cadeaux dans la hotte. */
const int CAPACITE_HOTTE = 3;

/** \brief Capacité de la hotte après avoir ramassé le bonus. */
const int CAPACITE_HOTTE_BONUS = 5;

/** \brief Nombre de niveaux du jeu. */
const int NB_NIVEAUX = 20;

/** \brief Nombre de vies au départ. */
const int NB_VIES = 3;

/** \brief Règle choisie quand un lutin touche le Père Noël (et qu'il reste des vies) :
 *  true  : les cadeaux de la hotte retombent sur la grille, là où il a été touché ;
 *  false : règle du cahier des charges, ils sont déposés dans le traîneau. */
const bool HOTTE_PERDUE_AU_CONTACT = true;

/** \brief Délai entre deux déplacements des cadeaux (en ms). */
const int DELAI_CADEAUX_MS = 1000;

/** \brief Délai entre deux déplacements des lutins (en ms). */
const int DELAI_LUTINS_MS = 500;

/** \brief Délai du chronomètre : une seconde (en ms). */
const int DELAI_CHRONO_MS = 1000;

#endif // DEFINES_H
