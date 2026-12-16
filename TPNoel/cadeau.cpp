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
    : m_position( positionDepart ),
      m_etat( SurTerrain )
{
}

/** -----------------------------------------------------------
    * \Brief Choisit une direction au hasard et renvoie la case voisine visée.
    * Le cadeau ne bouge pas encore : c'est la Partie qui vérifie si la case
    * est autorisée (dans la grille, pas un sapin, pas le traîneau) puis appelle allerA().
    * \return La case voisine choisie au hasard.
*/
QPoint Cadeau::destinationAuHasard() const
{
    // les 4 directions possibles : droite, gauche, bas, haut
    const QPoint directions[4] = { QPoint(1, 0), QPoint(-1, 0), QPoint(0, 1), QPoint(0, -1) };
    int tirage = std::rand() % 4;   // reste de la division par 4 : 0, 1, 2 ou 3

    return m_position + directions[tirage];
}

/** -----------------------------------------------------------
    * \Brief Place le cadeau sur une case.
    * \param caseGrille La nouvelle case du cadeau.
*/
void Cadeau::allerA( const QPoint & caseGrille )
{
    m_position = caseGrille;
}

/** -----------------------------------------------------------
    * \Brief Le cadeau est ramassé : il disparaît du terrain et va dans la hotte.
*/
void Cadeau::ramasser()
{
    m_etat = DansHotte;
}

/** -----------------------------------------------------------
    * \Brief Le cadeau passe de la hotte au traîneau : il y reste jusqu'à la fin du niveau.
*/
void Cadeau::deposer()
{
    m_etat = DansTraineau;
}

/** -----------------------------------------------------------
    * \Brief Le cadeau tombe de la hotte et réapparaît sur le terrain.
    * \param caseGrille La case où il retombe.
*/
void Cadeau::retomber( const QPoint & caseGrille )
{
    m_position = caseGrille;
    m_etat = SurTerrain;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case actuelle du cadeau.
*/
QPoint Cadeau::position() const
{
    return m_position;
}

/** -----------------------------------------------------------
    * \Brief Retourne où se trouve le cadeau (terrain, hotte ou traîneau).
*/
Cadeau::Etat Cadeau::etat() const
{
    return m_etat;
}

/** -----------------------------------------------------------
    * \Brief Indique si le cadeau est sur le terrain.
*/
bool Cadeau::estSurTerrain() const
{
    return m_etat == SurTerrain;
}

/** -----------------------------------------------------------
    * \Brief Dessine le cadeau s'il est encore sur le terrain.
    * \param scene La scène dans laquelle dessiner.
*/
void Cadeau::dessiner( QGraphicsScene * scene ) const
{
    if ( m_etat == SurTerrain )
        Utilitaire::dessinerCase( scene, "cadeau.png", m_position );
}
