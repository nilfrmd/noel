/**
 * \file partie.h
 * \brief Fichier de déclaration de la classe Partie.
 */

#ifndef PARTIE_H
#define PARTIE_H

#include "bonus.h"
#include "cadeau.h"
#include "lutin.h"
#include "niveau.h"
#include "perenoel.h"
#include "traineau.h"

#include <QGraphicsScene>
#include <QVector>

/** -----------------------------------------------------------
    * \Class Partie
    * \Brief Le modèle du jeu : contient tous les objets du niveau en cours et applique les règles.
*/
class Partie
{
public:
    /** \brief Les états possibles d'une partie. */
    enum Etat { EnCours, EnPause, NiveauReussi, Gagnee, Perdue };

    Partie();

    void recommencer();
    void passerNiveauSuivant();
    void basculerPause();

    void deplacerPereNoel( int dx, int dy );
    void deplacerCadeaux();
    void deplacerLutins();
    void decompterSeconde();

    Etat etat() const;
    int numeroNiveau() const;
    int tempsRestant() const;
    bool tempsEcoule() const;
    int nbCadeauxHotte() const;
    int capaciteHotte() const;
    int nbCadeauxDeposes() const;
    int nbCadeauxMission() const;
    int nbVies() const;
    int nbPas() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    void chargerNiveau( int numero );
    bool estCaseLibre( const QPoint & caseGrille ) const;
    void verifierContacts();
    void deposerHotte();
    void ramasserBonus( Bonus & bonus );
    void toucherParLutin();

    /** \brief La description du niveau en cours (sapins, durée...). */
    Niveau m_niveau;

    /** \brief Le personnage du joueur. */
    PereNoel m_pereNoel;

    /** \brief Le traîneau (départ et dépôt). */
    Traineau m_traineau;

    /** \brief Les bonus du niveau (grandes hottes et cookies). */
    QVector<Bonus> m_bonus;

    /** \brief Les cadeaux du niveau (9 au niveau 1, jusqu'à 14). */
    QVector<Cadeau> m_cadeaux;

    /** \brief Les lutins du niveau (2 au niveau 1, jusqu'à 6). */
    QVector<Lutin> m_lutins;

    /** \brief Le temps restant pour la mission, en secondes. */
    int m_tempsRestant;

    /** \brief L'état de la partie. */
    Etat m_etat;
};

#endif // PARTIE_H
