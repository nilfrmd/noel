/**
 * \file niveau.h
 * \brief Fichier de déclaration de la classe Niveau.
 */

#ifndef NIVEAU_H
#define NIVEAU_H

#include <QLine>
#include <QPoint>
#include <QStringList>
#include <QVector>

/** -----------------------------------------------------------
    * \Class Niveau
    * \Brief La description d'un niveau : durée, sapins, cadeaux, bonus (grande hotte, cookie)
    * et parcours des lutins.
    * Le niveau ne bouge pas : c'est la Partie qui crée les objets à partir de lui.
*/
class Niveau
{
public:
    Niveau( int numero = 1 );

    int numero() const;
    int dureeSecondes() const;
    QVector<QPoint> obstacles() const;
    QVector<QPoint> departsCadeaux() const;
    QVector<QLine> parcoursLutins() const;
    QVector<QPoint> positionsGrandesHottes() const;
    QVector<QPoint> positionsCookies() const;

    bool estObstacle( const QPoint & caseGrille ) const;

private:
    void lireCarte( const QStringList & carte );

    /** \brief Le numéro du niveau (1 à NB_NIVEAUX). */
    int m_numero;

    /** \brief Le temps accordé pour la mission, en secondes. */
    int m_dureeSecondes;

    /** \brief Les cases occupées par des sapins (infranchissables). */
    QVector<QPoint> m_obstacles;

    /** \brief Les cases de départ des cadeaux (leur nombre = la mission). */
    QVector<QPoint> m_departsCadeaux;

    /** \brief Le parcours de chaque lutin : un segment (début, fin). */
    QVector<QLine> m_parcoursLutins;

    /** \brief Les cases des bonus « grande hotte » (symbole H). */
    QVector<QPoint> m_positionsGrandesHottes;

    /** \brief Les cases des cookies (symbole K). */
    QVector<QPoint> m_positionsCookies;
};

#endif // NIVEAU_H
