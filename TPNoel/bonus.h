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
    * \Brief Un bonus posé sur la grille, ramassé par le Père Noël :
    * - GrandeHotte : la hotte peut contenir CAPACITE_HOTTE_BONUS cadeaux jusqu'à la fin du niveau ;
    * - Cookie : redonne une vie, seulement s'il en manque une (sinon il reste sur la grille).
*/
class Bonus
{
public:
    /** \brief Les sortes de bonus. */
    enum Type { GrandeHotte, Cookie };

    Bonus( QPoint position = QPoint(0, 0), Type type = GrandeHotte );

    void ramasser();

    QPoint position() const;
    Type type() const;
    bool estPresent() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    /** \brief La case du bonus. */
    QPoint m_position;

    /** \brief La sorte de bonus (grande hotte ou cookie). */
    Type m_type;

    /** \brief true tant que le bonus est sur la grille. */
    bool m_present;
};

#endif // BONUS_H
