/**
 * \file traineau.cpp
 * \brief Fichier d'implémentation de la classe Traineau.
 */

#include "traineau.h"
#include "defines.h"
#include "utilitaire.h"

/** -----------------------------------------------------------
    * \Brief Constructeur : le traîneau est en bas à gauche, vide.
*/
Traineau::Traineau()
    : m_position( 0, NB_LIGNES - 1 ),
      m_nbCadeauxDeposes( 0 )
{
}

/** -----------------------------------------------------------
    * \Brief Vide le traîneau (pour recommencer une partie).
*/
void Traineau::reset()
{
    m_nbCadeauxDeposes = 0;
}

/** -----------------------------------------------------------
    * \Brief Ajoute des cadeaux dans le traîneau.
    * \param nbCadeaux Le nombre de cadeaux déposés.
*/
void Traineau::deposer( int nbCadeaux )
{
    m_nbCadeauxDeposes += nbCadeaux;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case du traîneau.
*/
QPoint Traineau::position() const
{
    return m_position;
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux déposés.
*/
int Traineau::nbCadeauxDeposes() const
{
    return m_nbCadeauxDeposes;
}

/** -----------------------------------------------------------
    * \Brief Dessine le traîneau dans la scène.
    * \param scene La scène dans laquelle dessiner.
*/
void Traineau::dessiner( QGraphicsScene * scene ) const
{
    Utilitaire::dessinerCase( scene, "traineau.png", m_position );
}
