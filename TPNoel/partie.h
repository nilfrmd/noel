/**
 * \file partie.h
 * \brief Fichier de déclaration de la classe Partie.
 */

#ifndef PARTIE_H
#define PARTIE_H

#include "cadeau.h"
#include "lutin.h"
#include "perenoel.h"
#include "traineau.h"

#include <QGraphicsScene>
#include <QVector>

/** -----------------------------------------------------------
    * \Class Partie
    * \Brief Le modèle du jeu : contient tous les objets et applique les règles.
*/
class Partie
{
public:
    /** \brief Les états possibles d'une partie. */
    enum Etat { EnCours, EnPause, Gagnee, Perdue };

    Partie();

    void recommencer();
    void basculerPause();

    void deplacerPereNoel( int dx, int dy );
    void deplacerCadeaux();
    void deplacerLutins();

    Etat etat() const;
    int nbCadeauxHotte() const;
    int nbCadeauxDeposes() const;
    int nbVies() const;
    int nbPas() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    void verifierContacts();
    void deposerHotte();
    void toucherParLutin();

    /** \brief Le personnage du joueur. */
    PereNoel m_pereNoel;

    /** \brief Le traîneau (départ et dépôt). */
    Traineau m_traineau;

    /** \brief Les 9 cadeaux. */
    QVector<Cadeau> m_cadeaux;

    /** \brief Les 2 lutins (un horizontal, un vertical). */
    QVector<Lutin> m_lutins;

    /** \brief L'état de la partie. */
    Etat m_etat;
};

#endif // PARTIE_H
