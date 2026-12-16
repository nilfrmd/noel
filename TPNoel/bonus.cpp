/**
 * \file bonus.cpp
 * \brief Fichier d'implémentation de la classe Bonus.
 */

#include "bonus.h"
#include "utilitaire.h"

/** -----------------------------------------------------------
    * \Brief Constructeur.
    * \param position La case du bonus.
    * \param type La sorte de bonus (GrandeHotte ou Cookie).
*/
Bonus::Bonus( QPoint position, Type type )
    : m_position( position ),
      m_type( type ),
      m_present( true )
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
    * \Brief Retourne la sorte de bonus.
*/
Bonus::Type Bonus::type() const
{
    return m_type;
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
    if ( ! m_present )
        return;

    if ( m_type == GrandeHotte )
        Utilitaire::dessinerCase( scene, "bonus_hotte.png", m_position );
    else
        Utilitaire::dessinerCase( scene, "cookie.png", m_position );
}
