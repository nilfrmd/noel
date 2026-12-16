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
    *   C  cadeau       H  bonus « grande hotte »
    * Le traîneau est toujours en bas à gauche (colonne 0, ligne 9) : laisser un '.'.
    * Les lutins sont donnés à part : QLine(colonne début, ligne début, colonne fin, ligne fin).
    * Attention : aucun sapin sur le parcours d'un lutin, ni sur le traîneau.
    *
    * \param numero Le numéro du niveau (1 à NB_NIVEAUX).
*/
Niveau::Niveau( int numero )
    : m_numero( numero ),
      m_dureeSecondes( 0 ),
      m_aUnBonus( false )
{
    if ( m_numero < 1 ) m_numero = 1;
    if ( m_numero > NB_NIVEAUX ) m_numero = NB_NIVEAUX;

    if ( m_numero == 1 )
    {
        // Niveau 1 = le jeu du cahier des charges : 9 cadeaux, 2 lutins, pas de sapin.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << "..............."
            << "...C.......C..."
            << ".....C........."
            << "..............."     // lutin horizontal (ligne 3)
            << "..............."
            << "....C.....C..C."
            << "..............."
            << "..C.........C.."
            << "......C........"
            << "..............." );
        m_parcoursLutins << QLine( 1, 3, 13, 3 )     // horizontal
                         << QLine( 8, 0, 8, 9 );     // vertical
    }
    else if ( m_numero == 2 )
    {
        // Niveau 2 : 10 cadeaux, 3 lutins, des sapins et le bonus.
        m_dureeSecondes = 150;
        lireCarte( QStringList()
            << "..S..........C."
            << ".C.S......S...."
            << ".....C....S.C.."
            << "..............."     // lutin horizontal (ligne 3)
            << "...SS.C....SS.."
            << ".C..........C.."
            << "..............."     // lutin horizontal (ligne 6)
            << "..S..C...S...H."
            << "....S.....C..S."
            << "......C........" );
        m_parcoursLutins << QLine( 1, 3, 13, 3 )
                         << QLine( 8, 0, 8, 9 )
                         << QLine( 12, 6, 2, 6 );    // part de la droite
    }
    else
    {
        // Niveau 3 : 12 cadeaux, 4 lutins, plus de sapins et le bonus.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << ".C..S.....S..C."
            << "...S..C.C...S.."
            << ".S.C......S..C."
            << "..............."     // lutin horizontal (ligne 3)
            << "C.S.....S...S.."
            << "...C..S.C....C."
            << ".S........S...H"
            << "..............."     // lutin horizontal (ligne 7)
            << "..C.S...S.C.S.."
            << "..............." );
        m_parcoursLutins << QLine( 1, 3, 13, 3 )
                         << QLine( 13, 7, 1, 7 )
                         << QLine( 5, 0, 5, 9 )
                         << QLine( 11, 9, 11, 0 );   // part du bas
    }
}

/** -----------------------------------------------------------
    * \Brief Lit la carte et remplit les listes d'obstacles, de cadeaux et le bonus.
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
            {
                m_aUnBonus = true;
                m_positionBonus = caseGrille;
            }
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
    * \Brief Indique si le niveau contient un bonus.
*/
bool Niveau::aUnBonus() const
{
    return m_aUnBonus;
}

/** -----------------------------------------------------------
    * \Brief Retourne la case du bonus.
*/
QPoint Niveau::positionBonus() const
{
    return m_positionBonus;
}

/** -----------------------------------------------------------
    * \Brief Indique si une case contient un sapin.
    * \param caseGrille La case à tester.
*/
bool Niveau::estObstacle( const QPoint & caseGrille ) const
{
    return m_obstacles.contains( caseGrille );
}
