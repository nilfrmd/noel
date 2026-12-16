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
    case 1:
        // Niveau 1 = le jeu du cahier des charges : 9 cadeaux, 2 lutins, pas de sapin, pas de bonus.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << "..............."
            << "...C.......C..."
            << ".....C........."
            << "..............."
            << "..............."
            << "....C.....C..C."
            << "..............."
            << "..C.........C.."
            << "......C........"
            << "..............." );
        m_parcoursLutins
            << QLine( 1, 3, 13, 3 )
            << QLine( 8, 0, 8, 9 );
        break;

    case 2:
        // Niveau 2 : 10 cadeaux, 3 lutins, des sapins, une grande hotte et un cookie.
        m_dureeSecondes = 150;
        lireCarte( QStringList()
            << "..S..........C."
            << ".C.S......S...."
            << ".....C....S.C.."
            << "..............."
            << "...SS.C....SS.."
            << ".C....K.....C.."
            << "..............."
            << "..S..C...S...H."
            << "....S.....C..S."
            << "......C........" );
        m_parcoursLutins
            << QLine( 1, 3, 13, 3 )
            << QLine( 8, 0, 8, 9 )
            << QLine( 12, 6, 2, 6 );
        break;

    case 3:
        // Niveau 3 : 12 cadeaux, 4 lutins, plus de sapins.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << ".C..S...K.S..C."
            << "...S..C.C...S.."
            << ".S.C......S..C."
            << "..............."
            << "C.S.....S...S.."
            << "...C..S.C....C."
            << ".S........S...H"
            << "..............."
            << "..C.S...S.C.S.."
            << "..............." );
        m_parcoursLutins
            << QLine( 1, 3, 13, 3 )
            << QLine( 13, 7, 1, 7 )
            << QLine( 5, 0, 5, 9 )
            << QLine( 11, 9, 11, 0 );
        break;

    case 4:
        // Niveau 4 : 10 cadeaux, 3 lutins, 12 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 170;
        lireCarte( QStringList()
            << ".C..S.........."
            << "CK.....SS......"
            << ".....HS........"
            << ".S............."
            << "C..S..C.....S.."
            << "S....C.S.S....."
            << "...S.C.......C."
            << "..............."
            << "...C.........S."
            << "...........C..C" );
        m_parcoursLutins
            << QLine( 2, 9, 2, 2 )
            << QLine( 14, 7, 0, 7 )
            << QLine( 2, 3, 13, 3 );
        break;

    case 5:
        // Niveau 5 : 10 cadeaux, 3 lutins, 13 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 170;
        lireCarte( QStringList()
            << ".........H.S..."
            << "......SS......."
            << ".C............."
            << ".....S......CS."
            << ".....S..S...C.S"
            << ".C....C...C.C.."
            << ".....C..C.C...S"
            << "...........S..."
            << "......S.......S"
            << ".....S.K......." );
        m_parcoursLutins
            << QLine( 3, 7, 10, 7 )
            << QLine( 4, 7, 4, 0 )
            << QLine( 12, 2, 2, 2 );
        break;

    case 6:
        // Niveau 6 : 10 cadeaux, 3 lutins, 14 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 170;
        lireCarte( QStringList()
            << ".............S."
            << ".CS.C......S..."
            << "......C..K....."
            << "......C.S.....C"
            << "...S...C.SS...."
            << ".H......S.....C"
            << "..............."
            << ".SS....C......."
            << "...S..C.C......"
            << ".....S.S......S" );
        m_parcoursLutins
            << QLine( 12, 2, 12, 8 )
            << QLine( 13, 6, 3, 6 )
            << QLine( 12, 0, 0, 0 );
        break;

    case 7:
        // Niveau 7 : 11 cadeaux, 4 lutins, 15 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << ".C............."
            << "S..S...C..C...H"
            << "S.....S.SS.C..."
            << "..C..K.C...S..S"
            << "C....C........."
            << "S........C..S.C"
            << "S.............."
            << ".....C....S...."
            << ".........S..S.."
            << "...S..........." );
        m_parcoursLutins
            << QLine( 11, 6, 3, 6 )
            << QLine( 2, 0, 12, 0 )
            << QLine( 13, 8, 13, 2 )
            << QLine( 4, 7, 4, 2 );
        break;

    case 8:
        // Niveau 8 : 11 cadeaux, 4 lutins, 16 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << "HC.CC........SS"
            << "SC.C..........."
            << ".S.....SSS....."
            << ".S......C...C.."
            << "..............."
            << "...S......S...."
            << ".S...........S."
            << "....CS....S..C."
            << "..............S"
            << ".....C...S.C..K" );
        m_parcoursLutins
            << QLine( 14, 7, 14, 2 )
            << QLine( 2, 8, 11, 8 )
            << QLine( 2, 0, 2, 8 )
            << QLine( 14, 4, 1, 4 );
        break;

    case 9:
        // Niveau 9 : 11 cadeaux, 4 lutins, 17 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 170;
        lireCarte( QStringList()
            << ".S............C"
            << "C.............."
            << "C.S..S.H......."
            << "......S.C......"
            << "S.............."
            << "......SK.SSS..."
            << ".CS...SSC..C..."
            << ".S...C..S....C."
            << "............SS."
            << "........C.SC..." );
        m_parcoursLutins
            << QLine( 4, 9, 4, 2 )
            << QLine( 11, 4, 3, 4 )
            << QLine( 1, 1, 14, 1 )
            << QLine( 12, 0, 12, 7 );
        break;

    case 10:
        // Niveau 10 : 12 cadeaux, 4 lutins, 18 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 190;
        lireCarte( QStringList()
            << ".C...S.C..C...."
            << "S..C..SS.S..S.."
            << "......S.......S"
            << "..C.........C.."
            << ".......SSCC...."
            << ".HCK..........."
            << "..S....SS......"
            << "..............C"
            << "...SC..C......."
            << "......SSS.S...." );
        m_parcoursLutins
            << QLine( 3, 3, 11, 3 )
            << QLine( 13, 7, 1, 7 )
            << QLine( 11, 9, 11, 1 )
            << QLine( 5, 2, 5, 8 );
        break;

    case 11:
        // Niveau 11 : 12 cadeaux, 5 lutins, 19 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << ".C............."
            << "C.....S.SSC..C."
            << ".CC........SS.."
            << "..S............"
            << "S.........S...S"
            << "S.S............"
            << "S.....SS..CS..S"
            << ".S............."
            << "..C.C......HC.C"
            << "....K..S.S.C..." );
        m_parcoursLutins
            << QLine( 3, 8, 3, 0 )
            << QLine( 11, 5, 3, 5 )
            << QLine( 3, 2, 10, 2 )
            << QLine( 5, 9, 5, 0 )
            << QLine( 3, 7, 14, 7 );
        break;

    case 12:
        // Niveau 12 : 12 cadeaux, 5 lutins, 20 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 180;
        lireCarte( QStringList()
            << "S.....S.....CSS"
            << "......K.....S.."
            << "............HC."
            << "..S.C.C...C.SS."
            << "SS..........CS."
            << ".SS.....S..SC.."
            << "..............."
            << "....C...SS....."
            << "....S...C...S.."
            << "......CS..C.C.." );
        m_parcoursLutins
            << QLine( 2, 6, 11, 6 )
            << QLine( 3, 9, 3, 0 )
            << QLine( 5, 1, 5, 9 )
            << QLine( 10, 4, 3, 4 )
            << QLine( 10, 2, 0, 2 );
        break;

    case 13:
        // Niveau 13 : 13 cadeaux, 5 lutins, 21 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 190;
        lireCarte( QStringList()
            << "...........S..."
            << ".S....S.SC.KS.S"
            << "............S.."
            << "C...SSS...C...."
            << "..SS..C....SS.."
            << "..S.SC....C..C."
            << "CS............C"
            << "....SHS....C..."
            << "....C.S........"
            << "...S.C..C......" );
        m_parcoursLutins
            << QLine( 0, 2, 10, 2 )
            << QLine( 7, 0, 7, 9 )
            << QLine( 2, 0, 10, 0 )
            << QLine( 12, 6, 3, 6 )
            << QLine( 9, 2, 9, 9 );
        break;

    case 14:
        // Niveau 14 : 13 cadeaux, 5 lutins, 22 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 190;
        lireCarte( QStringList()
            << "...S...C....S.S"
            << "S...........S.."
            << ".K...C.S.S....."
            << "SC.S...SC.S...C"
            << "S..S....C....S."
            << ".............CC"
            << ".....C.....SC.."
            << "..CC.C..S.S...."
            << "..S............"
            << ".....SS...S..SH" );
        m_parcoursLutins
            << QLine( 4, 7, 4, 2 )
            << QLine( 6, 7, 6, 0 )
            << QLine( 10, 1, 3, 1 )
            << QLine( 3, 8, 12, 8 )
            << QLine( 0, 5, 10, 5 );
        break;

    case 15:
        // Niveau 15 : 13 cadeaux, 6 lutins, 23 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 190;
        lireCarte( QStringList()
            << "...CCSSCS....CC"
            << "..............."
            << ".C.S.CC........"
            << "SS..CSS.....S.."
            << ".............C."
            << "..S..H...S..S.."
            << "..SSSSSC...SKS."
            << "...........S.C."
            << ".....C...S..SS."
            << "..............." );
        m_parcoursLutins
            << QLine( 8, 9, 8, 2 )
            << QLine( 10, 7, 2, 7 )
            << QLine( 10, 9, 10, 0 )
            << QLine( 2, 1, 11, 1 )
            << QLine( 14, 1, 14, 8 )
            << QLine( 12, 4, 1, 4 );
        break;

    case 16:
        // Niveau 16 : 14 cadeaux, 6 lutins, 24 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 200;
        lireCarte( QStringList()
            << ".S..SSS...S...S"
            << "............S.."
            << "S....K....SC..."
            << "...C.CS..SS.CC."
            << "......C...S.SC."
            << "....C.S......S."
            << "...........SCS."
            << ".C.CC....S....."
            << "............SS."
            << "......HS.CSS.C." );
        m_parcoursLutins
            << QLine( 7, 1, 7, 7 )
            << QLine( 3, 8, 11, 8 )
            << QLine( 11, 1, 0, 1 )
            << QLine( 2, 2, 2, 9 )
            << QLine( 10, 6, 3, 6 )
            << QLine( 14, 2, 14, 8 );
        break;

    case 17:
        // Niveau 17 : 14 cadeaux, 6 lutins, 25 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 200;
        lireCarte( QStringList()
            << ".SS............"
            << "....S..C....C.S"
            << "S.S.S.SSSS....."
            << ".KC.S....C..S.."
            << "..SS...C.C..C.."
            << "...........C..."
            << "..SC...S.S....S"
            << ".CC............"
            << "..S...H..C..CSS"
            << "....SS....S.C.." );
        m_parcoursLutins
            << QLine( 5, 0, 5, 8 )
            << QLine( 3, 0, 14, 0 )
            << QLine( 3, 7, 12, 7 )
            << QLine( 10, 7, 10, 0 )
            << QLine( 10, 5, 0, 5 )
            << QLine( 13, 0, 13, 7 );
        break;

    case 18:
        // Niveau 18 : 14 cadeaux, 6 lutins, 26 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 200;
        lireCarte( QStringList()
            << "..S......S.C.C."
            << ".SK.CS.....S..."
            << ".............S."
            << "....CH....SC.SS"
            << ".S............S"
            << "..S..S.S.CSC.S."
            << "..............."
            << ".C..SSC...S...S"
            << "....SCS.S..S..."
            << "....C...CCSS..C" );
        m_parcoursLutins
            << QLine( 12, 0, 12, 8 )
            << QLine( 11, 2, 0, 2 )
            << QLine( 8, 0, 8, 7 )
            << QLine( 2, 4, 13, 4 )
            << QLine( 3, 2, 3, 8 )
            << QLine( 11, 6, 0, 6 );
        break;

    case 19:
        // Niveau 19 : 14 cadeaux, 6 lutins, 27 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 200;
        lireCarte( QStringList()
            << "S.S..C..C.CSSS."
            << "..............."
            << "S.C..C.CC..S.C."
            << "S.S............"
            << ".S......S.H...."
            << "..S.SS.C...S.S."
            << "..S..SCS.S.C.S."
            << "..............."
            << "..KSC..SS......"
            << "...S..S..C.C.S." );
        m_parcoursLutins
            << QLine( 12, 7, 2, 7 )
            << QLine( 3, 1, 3, 7 )
            << QLine( 14, 8, 14, 0 )
            << QLine( 1, 1, 13, 1 )
            << QLine( 12, 8, 12, 1 )
            << QLine( 3, 3, 14, 3 );
        break;

    case 20:
        // Niveau 20 : 14 cadeaux, 6 lutins, 28 sapins, une grande hotte et un cookie.
        m_dureeSecondes = 190;
        lireCarte( QStringList()
            << "....SS......C.S"
            << "SKS.....S....CS"
            << ".SSCS.S.SC.S..."
            << "C.S...SS...S..."
            << "S.............C"
            << "C.SHS..C...C.S."
            << ".............C."
            << "....C....C...SS"
            << "..S...........S"
            << ".....SS..CCS..." );
        m_parcoursLutins
            << QLine( 1, 4, 13, 4 )
            << QLine( 12, 8, 12, 2 )
            << QLine( 4, 8, 11, 8 )
            << QLine( 5, 1, 5, 8 )
            << QLine( 3, 6, 11, 6 )
            << QLine( 10, 7, 10, 0 );
        break;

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
