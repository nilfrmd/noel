/**
 * \file niveau.cpp
 * \brief Fichier d'implémentation de la classe Niveau.
 */

#include "niveau.h"
#include "defines.h"

/** -----------------------------------------------------------
    * \Brief Constructeur : prépare les données du niveau demandé.
    *
    * Chaque niveau est dessiné sous forme de carte de 10 lignes de 15 caractères :
    *   .  neige        S  sapin (obstacle)
    *   C  cadeau       H  bonus « grande hotte »     K  cookie (redonne une vie)
    * Le traîneau est toujours en bas à gauche (colonne 0, ligne 9) : laisser un '.'.
    * Les lutins sont donnés à part : QLine(colonne début, ligne début, colonne fin, ligne fin).
    * Le lutin part de la première case, vers la seconde.
    * Attention : aucun sapin sur le parcours d'un lutin, ni sur le traîneau,
    * et chaque case libre doit être atteignable depuis le traîneau.
    *
    * Les niveaux 1 à 3 ont été écrits à la main. Les niveaux 4 à 20 ont été tirés
    * au hasard par un petit programme, puis vérifiés (mêmes règles), et recopiés ici.
    *
    * \param numero Le numéro du niveau (1 à NB_NIVEAUX).
*/
Niveau::Niveau( int numero )
    : m_numero( numero ),
      m_dureeSecondes( 0 )
{
    if ( m_numero < 1 ) m_numero = 1;
    if ( m_numero > NB_NIVEAUX ) m_numero = NB_NIVEAUX;

    switch ( m_numero )
    {
@@NIVEAUX@@
    }
}

/** -----------------------------------------------------------
    * \Brief Lit la carte et remplit les listes d'obstacles, de cadeaux et de bonus.
    * \param carte Les 10 lignes de 15 caractères.
*/
void Niveau::lireCarte( const QStringList & carte )
{
    for ( int ligne = 0; ligne < carte.size() && ligne < NB_LIGNES; ligne++ )
    {
        for ( int colonne = 0; colonne < carte[ligne].size() && colonne < NB_COLONNES; colonne++ )
        {
            QChar symbole = carte[ligne][colonne];
            QPoint caseGrille( colonne, ligne );

            if ( symbole == 'S' )
                m_obstacles.append( caseGrille );
            else if ( symbole == 'C' )
                m_departsCadeaux.append( caseGrille );
            else if ( symbole == 'H' )
                m_positionsGrandesHottes.append( caseGrille );
            else if ( symbole == 'K' )
                m_positionsCookies.append( caseGrille );
        }
    }
}

/** -----------------------------------------------------------
    * \Brief Retourne le numéro du niveau.
*/
int Niveau::numero() const
{
    return m_numero;
}

/** -----------------------------------------------------------
    * \Brief Retourne le temps accordé pour la mission (en secondes).
*/
int Niveau::dureeSecondes() const
{
    return m_dureeSecondes;
}

/** -----------------------------------------------------------
    * \Brief Retourne les cases des sapins.
*/
QVector<QPoint> Niveau::obstacles() const
{
    return m_obstacles;
}

/** -----------------------------------------------------------
    * \Brief Retourne les cases de départ des cadeaux.
*/
QVector<QPoint> Niveau::departsCadeaux() const
{
    return m_departsCadeaux;
}

/** -----------------------------------------------------------
    * \Brief Retourne les parcours des lutins.
*/
QVector<QLine> Niveau::parcoursLutins() const
{
    return m_parcoursLutins;
}

/** -----------------------------------------------------------
    * \Brief Retourne les cases des bonus « grande hotte ».
*/
QVector<QPoint> Niveau::positionsGrandesHottes() const
{
    return m_positionsGrandesHottes;
}

/** -----------------------------------------------------------
    * \Brief Retourne les cases des cookies.
*/
QVector<QPoint> Niveau::positionsCookies() const
{
    return m_positionsCookies;
}

/** -----------------------------------------------------------
    * \Brief Indique si une case contient un sapin.
    * \param caseGrille La case à tester.
*/
bool Niveau::estObstacle( const QPoint & caseGrille ) const
{
    return m_obstacles.contains( caseGrille );
}
