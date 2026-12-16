/**
 * \file perenoel.cpp
 * \brief Fichier d'implémentation de la classe PereNoel.
 */

#include "perenoel.h"
#include "defines.h"
#include "utilitaire.h"

/** -----------------------------------------------------------
    * \Brief Constructeur : hotte vide, 3 vies, 0 pas.
*/
PereNoel::PereNoel()
    : m_position( 0, 0 ),
      m_nbCadeauxHotte( 0 ),
      m_capaciteHotte( CAPACITE_HOTTE ),
      m_nbVies( NB_VIES ),
      m_nbPas( 0 )
{
}

/** -----------------------------------------------------------
    * \Brief Remet le Père Noël dans son état de départ (nouvelle partie) :
    * 3 vies, 0 pas, hotte vide et normale, sur le traîneau.
    * \param depart La case de départ (le traîneau).
*/
void PereNoel::reset( const QPoint & depart )
{
    preparerNiveau( depart );
    m_nbVies = NB_VIES;
    m_nbPas = 0;
}

/** -----------------------------------------------------------
    * \Brief Prépare le Père Noël pour un nouveau niveau : retour au traîneau,
    * hotte vide et capacité normale. Les vies et les pas sont conservés.
    * \param depart La case de départ (le traîneau).
*/
void PereNoel::preparerNiveau( const QPoint & depart )
{
    m_position = depart;
    m_nbCadeauxHotte = 0;
    m_capaciteHotte = CAPACITE_HOTTE;
}

/** -----------------------------------------------------------
    * \Brief Déplace le Père Noël d'une case, sans sortir du terrain.
    * \param dx Le déplacement en colonnes (-1, 0 ou 1).
    * \param dy Le déplacement en lignes (-1, 0 ou 1).
    * \return true si le déplacement a eu lieu, false s'il est bloqué par le bord.
*/
bool PereNoel::deplacer( int dx, int dy )
{
    QPoint destination = m_position + QPoint( dx, dy );

    if ( ! Utilitaire::estDansGrille(destination) )
        return false;   // bord du terrain : on ne bouge pas, on ne compte pas de pas

    m_position = destination;
    m_nbPas++;
    return true;
}

/** -----------------------------------------------------------
    * \Brief Place directement le Père Noël sur une case (retour au traîneau).
    * \param caseGrille La case où le placer.
*/
void PereNoel::placer( const QPoint & caseGrille )
{
    m_position = caseGrille;
}

/** -----------------------------------------------------------
    * \Brief Indique si la hotte est pleine.
*/
bool PereNoel::hottePleine() const
{
    return m_nbCadeauxHotte >= m_capaciteHotte;
}

/** -----------------------------------------------------------
    * \Brief Ajoute un cadeau dans la hotte (si elle n'est pas pleine).
*/
void PereNoel::mettreDansHotte()
{
    if ( ! hottePleine() )
        m_nbCadeauxHotte++;
}

/** -----------------------------------------------------------
    * \Brief Agrandit la hotte (bonus ramassé).
    * \param nouvelleCapacite Le nouveau nombre maximum de cadeaux.
*/
void PereNoel::agrandirHotte( int nouvelleCapacite )
{
    m_capaciteHotte = nouvelleCapacite;
}

/** -----------------------------------------------------------
    * \Brief Vide la hotte.
    * \return Le nombre de cadeaux qui étaient dans la hotte.
*/
int PereNoel::viderHotte()
{
    int nb = m_nbCadeauxHotte;
    m_nbCadeauxHotte = 0;
    return nb;
}

/** -----------------------------------------------------------
    * \Brief Retire une vie (sans descendre sous zéro).
*/
void PereNoel::perdreVie()
{
    if ( m_nbVies > 0 )
        m_nbVies--;
}

/** -----------------------------------------------------------
    * \Brief Ajoute une vie (sans dépasser NB_VIES).
*/
void PereNoel::gagnerVie()
{
    if ( m_nbVies < NB_VIES )
        m_nbVies++;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case actuelle du Père Noël.
*/
QPoint PereNoel::position() const
{
    return m_position;
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux dans la hotte.
*/
int PereNoel::nbCadeauxHotte() const
{
    return m_nbCadeauxHotte;
}

/** -----------------------------------------------------------
    * \Brief Retourne la capacité de la hotte (3, ou 5 avec le bonus).
*/
int PereNoel::capaciteHotte() const
{
    return m_capaciteHotte;
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de vies restantes.
*/
int PereNoel::nbVies() const
{
    return m_nbVies;
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de pas effectués.
*/
int PereNoel::nbPas() const
{
    return m_nbPas;
}

/** -----------------------------------------------------------
    * \Brief Dessine le Père Noël.
    * \param scene La scène dans laquelle dessiner.
*/
void PereNoel::dessiner( QGraphicsScene * scene ) const
{
    Utilitaire::dessinerCase( scene, "pere_noel.png", m_position );
}
