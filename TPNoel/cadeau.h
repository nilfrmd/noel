/**
 * \file cadeau.h
 * \brief Fichier de déclaration de la classe Cadeau.
 */

#ifndef CADEAU_H
#define CADEAU_H

#include <QGraphicsScene>
#include <QPoint>

/** -----------------------------------------------------------
    * \Class Cadeau
    * \Brief Un cadeau perdu : il se déplace au hasard tant qu'il est sur le terrain.
*/
class Cadeau
{
public:
    /** \brief Où se trouve le cadeau. */
    enum Etat { SurTerrain, DansHotte, DansTraineau };

    Cadeau( QPoint positionDepart = QPoint(0, 0) );

    QPoint destinationAuHasard() const;
    void allerA( const QPoint & caseGrille );
    void ramasser();
    void deposer();
    void retomber( const QPoint & caseGrille );

    QPoint position() const;
    Etat etat() const;
    bool estSurTerrain() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    /** \brief La case actuelle du cadeau (sa dernière case s'il n'est plus sur le terrain). */
    QPoint m_position;

    /** \brief Sur le terrain, dans la hotte ou dans le traîneau. */
    Etat m_etat;
};

#endif // CADEAU_H
