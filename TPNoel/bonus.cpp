/**
 * \file bonus.cpp
 * \brief Fichier d'implémentation de la classe Bonus.
 */

#include "bonus.h"
#include "utilitaire.h"

/** -----------------------------------------------------------
    * \Brief Constructeur.
    * \param position La case du bonus.
    * \param present false si le niveau n'a pas de bonus.
*/
Bonus::Bonus( QPoint position, bool present )
    : m_position( position ),
      m_present( present )
{
}

/** -----------------------------------------------------------
    * \Brief Le bonus est ramassé : il disparaît de la grille.
*/
void Bonus::ramasser()
{
    m_present = false;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case du bonus.
*/
QPoint Bonus::position() const
{
    return m_position;
}

/** -----------------------------------------------------------
    * \Brief Indique si le bonus est encore sur la grille.
*/
bool Bonus::estPresent() const
{
    return m_present;
}

/** -----------------------------------------------------------
    * \Brief Dessine le bonus s'il est encore sur la grille.
    * \param scene La scène dans laquelle dessiner.
*/
void Bonus::dessiner( QGraphicsScene * scene ) const
{
    if ( m_present )
        Utilitaire::dessinerCase( scene, "bonus_hotte.png", m_position );
}
