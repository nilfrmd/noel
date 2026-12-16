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
    Cadeau( QPoint positionDepart = QPoint(0, 0) );

    void reset();
    void deplacerAuHasard( const QPoint & positionTraineau );
    void ramasser();

    QPoint position() const;
    bool estSurTerrain() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    /** \brief La case de départ (pour recommencer). */
    QPoint m_positionDepart;

    /** \brief La case actuelle du cadeau. */
    QPoint m_position;

    /** \brief true tant que le cadeau n'a pas été ramassé. */
    bool m_surTerrain;
};

#endif // CADEAU_H
