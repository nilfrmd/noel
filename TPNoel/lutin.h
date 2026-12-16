/**
 * \file lutin.h
 * \brief Fichier de déclaration de la classe Lutin.
 */

#ifndef LUTIN_H
#define LUTIN_H

#include <QGraphicsScene>
#include <QPoint>

/** -----------------------------------------------------------
    * \Class Lutin
    * \Brief Un lutin ennemi qui patrouille en ligne droite entre deux cases.
*/
class Lutin
{
public:
    Lutin( QPoint debut = QPoint(0, 0), QPoint fin = QPoint(0, 0) );

    void reset();
    void avancer();

    QPoint position() const;

    void dessiner( QGraphicsScene * scene ) const;
    void dessinerParcours( QGraphicsScene * scene ) const;

private:
    bool estSurParcours( const QPoint & caseGrille ) const;

    /** \brief Première extrémité du parcours (et case de départ). */
    QPoint m_debut;

    /** \brief Seconde extrémité du parcours. */
    QPoint m_fin;

    /** \brief La case actuelle du lutin. */
    QPoint m_position;

    /** \brief Le pas du lutin : (1,0), (-1,0), (0,1) ou (0,-1). */
    QPoint m_direction;
};

#endif // LUTIN_H
