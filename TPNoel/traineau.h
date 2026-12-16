/**
 * \file traineau.h
 * \brief Fichier de déclaration de la classe Traineau.
 */

#ifndef TRAINEAU_H
#define TRAINEAU_H

#include <QGraphicsScene>
#include <QPoint>

/** -----------------------------------------------------------
    * \Class Traineau
    * \Brief Le traîneau : point de départ du Père Noël et lieu de dépôt des cadeaux.
*/
class Traineau
{
public:
    Traineau();

    void reset();
    void deposer( int nbCadeaux );

    QPoint position() const;
    int nbCadeauxDeposes() const;

    void dessiner( QGraphicsScene * scene ) const;

private:
    /** \brief La case du traîneau (en bas à gauche). */
    QPoint m_position;

    /** \brief Le nombre de cadeaux déjà déposés (0 à 9). */
    int m_nbCadeauxDeposes;
};

#endif // TRAINEAU_H
