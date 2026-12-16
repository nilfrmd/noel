/**
 * \file lutin.cpp
 * \brief Fichier d'implémentation de la classe Lutin.
 */

#include "lutin.h"
#include "utilitaire.h"

#include <QtGlobal>

/** -----------------------------------------------------------
    * \Brief Constructeur.
    * Le parcours doit être horizontal (même ligne) ou vertical (même colonne).
    * \param debut La première extrémité du parcours (case de départ).
    * \param fin La seconde extrémité du parcours.
*/
Lutin::Lutin( QPoint debut, QPoint fin )
    : m_debut( debut ),
      m_fin( fin )
{
    reset();
}

/** -----------------------------------------------------------
    * \Brief Replace le lutin au début de son parcours, tourné vers la fin.
*/
void Lutin::reset()
{
    m_position = m_debut;

    if ( m_debut.y() == m_fin.y() )        // parcours horizontal
        m_direction = QPoint( m_fin.x() > m_debut.x() ? 1 : -1, 0 );
    else                                   // parcours vertical
        m_direction = QPoint( 0, m_fin.y() > m_debut.y() ? 1 : -1 );
}

/** -----------------------------------------------------------
    * \Brief Avance d'une case. Au bout du parcours, fait demi-tour.
*/
void Lutin::avancer()
{
    QPoint suivante = m_position + m_direction;

    if ( ! estSurParcours(suivante) )
    {
        m_direction = -m_direction;          // demi-tour
        suivante = m_position + m_direction;
    }

    m_position = suivante;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case actuelle du lutin.
*/
QPoint Lutin::position() const
{
    return m_position;
}

/** -----------------------------------------------------------
    * \Brief Indique si une case fait partie du parcours (entre m_debut et m_fin).
    * \param caseGrille La case à tester.
*/
bool Lutin::estSurParcours( const QPoint & caseGrille ) const
{
    return caseGrille.x() >= qMin(m_debut.x(), m_fin.x())
        && caseGrille.x() <= qMax(m_debut.x(), m_fin.x())
        && caseGrille.y() >= qMin(m_debut.y(), m_fin.y())
        && caseGrille.y() <= qMax(m_debut.y(), m_fin.y());
}

/** -----------------------------------------------------------
    * \Brief Dessine le lutin.
    * \param scene La scène dans laquelle dessiner.
*/
void Lutin::dessiner( QGraphicsScene * scene ) const
{
    Utilitaire::dessinerCase( scene, "lutin.png", m_position );
}

/** -----------------------------------------------------------
    * \Brief Dessine le chemin de patrouille (neige tassée) sous le lutin.
    * \param scene La scène dans laquelle dessiner.
*/
void Lutin::dessinerParcours( QGraphicsScene * scene ) const
{
    QPoint caseGrille = m_debut;
    QPoint pas = ( m_debut.y() == m_fin.y() ) ? QPoint( m_fin.x() > m_debut.x() ? 1 : -1, 0 )
                                              : QPoint( 0, m_fin.y() > m_debut.y() ? 1 : -1 );
    while ( estSurParcours(caseGrille) )
    {
        Utilitaire::dessinerCase( scene, "chemin.png", caseGrille );
        caseGrille += pas;
    }
}
