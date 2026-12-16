/**
 * \file perenoel.h
 * \brief Fichier de déclaration de la classe PereNoel.
 */

#ifndef PERENOEL_H
#define PERENOEL_H

#include <QGraphicsScene>
#include <QPoint>

/** -----------------------------------------------------------
    * \Class PereNoel
    * \Brief Le personnage du joueur : sa position, sa hotte, ses vies et ses pas.
*/
class PereNoel
{
public:
    PereNoel();

    void reset( const QPoint & depart );
    void preparerNiveau( const QPoint & depart );
    bool deplacer( int dx, int dy );
    void placer( const QPoint & caseGrille );

    bool hottePleine() const;
    void mettreDansHotte();
    void agrandirHotte( int nouvelleCapacite );
    int viderHotte();
    void perdreVie();
    void gagnerVie();

    QPoint position() const;
    int nbCadeauxHotte() const;
    int capaciteHotte() const;
    int nbVies() const;
    int nbPas() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    /** \brief La case actuelle du Père Noël. */
    QPoint m_position;

    /** \brief Le nombre de cadeaux dans la hotte (0 à m_capaciteHotte). */
    int m_nbCadeauxHotte;

    /** \brief Le nombre maximum de cadeaux dans la hotte (3, ou 5 avec le bonus). */
    int m_capaciteHotte;

    /** \brief Le nombre de vies restantes (3 au départ). */
    int m_nbVies;

    /** \brief Le nombre de pas effectués. */
    int m_nbPas;
};

#endif // PERENOEL_H
