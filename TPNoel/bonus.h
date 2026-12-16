/**
 * \file bonus.h
 * \brief Fichier de déclaration de la classe Bonus.
 */

#ifndef BONUS_H
#define BONUS_H

#include <QGraphicsScene>
#include <QPoint>

/** -----------------------------------------------------------
    * \Class Bonus
    * \Brief Le bonus « grande hotte » posé sur la grille : une fois ramassé,
    * la hotte peut contenir CAPACITE_HOTTE_BONUS cadeaux jusqu'à la fin du niveau.
*/
class Bonus
{
public:
    Bonus( QPoint position = QPoint(0, 0), bool present = false );

    void ramasser();

    QPoint position() const;
    bool estPresent() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    /** \brief La case du bonus. */
    QPoint m_position;

    /** \brief true tant que le bonus est sur la grille. */
    bool m_present;
};

#endif // BONUS_H
