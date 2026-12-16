/**
 * \file cadeau.cpp
 * \brief Fichier d'implémentation de la classe Cadeau.
 */

#include "cadeau.h"
#include "utilitaire.h"

#include <cstdlib>   // std::rand()

/** -----------------------------------------------------------
    * \Brief Constructeur.
    * \param positionDepart La case où le cadeau apparaît.
*/
Cadeau::Cadeau( QPoint positionDepart )
    : m_positionDepart( positionDepart ),
      m_position( positionDepart ),
      m_surTerrain( true )
{
}

/** -----------------------------------------------------------
    * \Brief Remet le cadeau à sa case de départ, sur le terrain.
*/
void Cadeau::reset()
{
    m_position = m_positionDepart;
    m_surTerrain = true;
}

/** -----------------------------------------------------------
    * \Brief Choisit une direction au hasard et avance d'une case.
    * Le cadeau ne bouge pas si la case visée est hors du terrain
    * ou si c'est le traîneau.
    * \param positionTraineau La case du traîneau (interdite aux cadeaux).
*/
void Cadeau::deplacerAuHasard( const QPoint & positionTraineau )
{
    if ( ! m_surTerrain )
        return;     // un cadeau ramassé ne bouge plus

    // les 4 directions possibles : droite, gauche, bas, haut
    const QPoint directions[4] = { QPoint(1, 0), QPoint(-1, 0), QPoint(0, 1), QPoint(0, -1) };
    int tirage = std::rand() % 4;   // reste de la division par 4 : 0, 1, 2 ou 3

    QPoint destination = m_position + directions[tirage];

    if ( Utilitaire::estDansGrille(destination) && destination != positionTraineau )
        m_position = destination;
}

/** -----------------------------------------------------------
    * \Brief Le cadeau est ramassé : il disparaît du terrain.
*/
void Cadeau::ramasser()
{
    m_surTerrain = false;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case actuelle du cadeau.
*/
QPoint Cadeau::position() const
{
    return m_position;
}

/** -----------------------------------------------------------
    * \Brief Indique si le cadeau est encore sur le terrain.
*/
bool Cadeau::estSurTerrain() const
{
    return m_surTerrain;
}

/** -----------------------------------------------------------
    * \Brief Dessine le cadeau s'il est encore sur le terrain.
    * \param scene La scène dans laquelle dessiner.
*/
void Cadeau::dessiner( QGraphicsScene * scene ) const
{
    if ( m_surTerrain )
        Utilitaire::dessinerCase( scene, "cadeau.png", m_position );
}
