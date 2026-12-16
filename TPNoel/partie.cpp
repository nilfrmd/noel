/**
 * \file partie.cpp
 * \brief Fichier d'implémentation de la classe Partie.
 */

#include "partie.h"
#include "defines.h"
#include "utilitaire.h"

#include <QBrush>
#include <QFont>
#include <QGraphicsSimpleTextItem>
#include <QPen>

/** -----------------------------------------------------------
    * \Brief Constructeur : crée les 9 cadeaux et les 2 lutins, puis prépare la partie.
*/
Partie::Partie()
    : m_etat( EnCours )
{
    // les cases de départ des 9 cadeaux (colonne, ligne)
    const QPoint departsCadeaux[NB_CADEAUX] = {
        QPoint(3, 1), QPoint(11, 1), QPoint(4, 5),  QPoint(2, 7),  QPoint(12, 7),
        QPoint(13, 5), QPoint(6, 8), QPoint(10, 5), QPoint(5, 2)
    };
    for ( int i = 0; i < NB_CADEAUX; i++ )
        m_cadeaux.append( Cadeau(departsCadeaux[i]) );

    // lutin horizontal : ligne 3, de la colonne 1 à la colonne 13
    m_lutins.append( Lutin(QPoint(1, 3), QPoint(13, 3)) );
    // lutin vertical : colonne 8, de la ligne 0 à la ligne 9
    // (le traîneau en (0, 9) n'est sur aucun des deux parcours)
    m_lutins.append( Lutin(QPoint(8, 0), QPoint(8, 9)) );

    recommencer();
}

/** -----------------------------------------------------------
    * \Brief Remet tout à zéro : positions, 9 cadeaux, 3 vies, hotte vide, compteurs à 0.
*/
void Partie::recommencer()
{
    m_traineau.reset();
    m_pereNoel.reset( m_traineau.position() );   // départ sur le traîneau

    for ( Cadeau & cadeau : m_cadeaux )
        cadeau.reset();

    for ( Lutin & lutin : m_lutins )
        lutin.reset();

    m_etat = EnCours;
}

/** -----------------------------------------------------------
    * \Brief Met en pause ou reprend la partie (sans effet si elle est finie).
*/
void Partie::basculerPause()
{
    if ( m_etat == EnCours )
        m_etat = EnPause;
    else if ( m_etat == EnPause )
        m_etat = EnCours;
}

/** -----------------------------------------------------------
    * \Brief Déplace le Père Noël d'une case (appelé par les flèches du clavier).
    * \param dx Le déplacement en colonnes.
    * \param dy Le déplacement en lignes.
*/
void Partie::deplacerPereNoel( int dx, int dy )
{
    if ( m_etat != EnCours )
        return;     // en pause ou partie finie : le joueur ne bouge pas

    if ( m_pereNoel.deplacer(dx, dy) )
        verifierContacts();
}

/** -----------------------------------------------------------
    * \Brief Chaque cadeau encore sur le terrain tente un pas au hasard (appelé chaque seconde).
*/
void Partie::deplacerCadeaux()
{
    if ( m_etat != EnCours )
        return;

    for ( Cadeau & cadeau : m_cadeaux )
        cadeau.deplacerAuHasard( m_traineau.position() );

    // un cadeau peut arriver sur le Père Noël immobile : il est ramassé
    verifierContacts();
}

/** -----------------------------------------------------------
    * \Brief Chaque lutin avance d'une case (appelé toutes les 0,5 s).
*/
void Partie::deplacerLutins()
{
    if ( m_etat != EnCours )
        return;

    for ( Lutin & lutin : m_lutins )
        lutin.avancer();

    verifierContacts();
}

/** -----------------------------------------------------------
    * \Brief Applique les règles après chaque mouvement :
    * 1) contact avec un lutin, 2) ramassage des cadeaux, 3) arrivée au traîneau.
*/
void Partie::verifierContacts()
{
    QPoint ici = m_pereNoel.position();

    // 1) un lutin sur la même case ?
    for ( const Lutin & lutin : m_lutins )
    {
        if ( lutin.position() == ici )
        {
            toucherParLutin();
            return;     // le Père Noël a changé de case : on s'arrête là
        }
    }

    // 2) des cadeaux sur la même case ? (plusieurs possibles)
    for ( Cadeau & cadeau : m_cadeaux )
    {
        if ( cadeau.estSurTerrain() && cadeau.position() == ici && ! m_pereNoel.hottePleine() )
        {
            cadeau.ramasser();
            m_pereNoel.mettreDansHotte();
        }
    }

    // 3) sur le traîneau ? dépôt automatique
    if ( ici == m_traineau.position() )
        deposerHotte();
}

/** -----------------------------------------------------------
    * \Brief Vide la hotte dans le traîneau et teste la victoire.
*/
void Partie::deposerHotte()
{
    m_traineau.deposer( m_pereNoel.viderHotte() );

    if ( m_traineau.nbCadeauxDeposes() == NB_CADEAUX )
        m_etat = Gagnee;
}

/** -----------------------------------------------------------
    * \Brief Le Père Noël touche un lutin : une vie en moins.
    * S'il reste des vies : retour au traîneau avec dépôt de la hotte. Sinon : défaite.
*/
void Partie::toucherParLutin()
{
    m_pereNoel.perdreVie();

    if ( m_pereNoel.nbVies() == 0 )
    {
        m_etat = Perdue;
    }
    else
    {
        m_pereNoel.placer( m_traineau.position() );
        deposerHotte();
    }
}

/** -----------------------------------------------------------
    * \Brief Retourne l'état de la partie.
*/
Partie::Etat Partie::etat() const
{
    return m_etat;
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux dans la hotte.
*/
int Partie::nbCadeauxHotte() const
{
    return m_pereNoel.nbCadeauxHotte();
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux déposés dans le traîneau.
*/
int Partie::nbCadeauxDeposes() const
{
    return m_traineau.nbCadeauxDeposes();
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de vies restantes.
*/
int Partie::nbVies() const
{
    return m_pereNoel.nbVies();
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de pas du Père Noël.
*/
int Partie::nbPas() const
{
    return m_pereNoel.nbPas();
}

/** -----------------------------------------------------------
    * \Brief Dessine tout le terrain. L'ordre compte : ce qui est dessiné
    * en dernier passe au-dessus.
    * \param scene La scène dans laquelle dessiner.
*/
void Partie::dessiner( QGraphicsScene * scene ) const
{
    // 1) le sol enneigé
    for ( int ligne = 0; ligne < NB_LIGNES; ligne++ )
        for ( int colonne = 0; colonne < NB_COLONNES; colonne++ )
            Utilitaire::dessinerCase( scene, "neige.png", QPoint(colonne, ligne) );

    // 2) les chemins des lutins
    for ( const Lutin & lutin : m_lutins )
        lutin.dessinerParcours( scene );

    // 3) le traîneau, les cadeaux, les lutins, puis le Père Noël au-dessus
    m_traineau.dessiner( scene );

    for ( const Cadeau & cadeau : m_cadeaux )
        cadeau.dessiner( scene );

    // plusieurs cadeaux sur une même case : on affiche "x2", "x3"...
    for ( int i = 0; i < m_cadeaux.size(); i++ )
    {
        if ( ! m_cadeaux[i].estSurTerrain() )
            continue;
        int nbSurCase = 0;
        bool premier = true;
        for ( int j = 0; j < m_cadeaux.size(); j++ )
        {
            if ( m_cadeaux[j].estSurTerrain() && m_cadeaux[j].position() == m_cadeaux[i].position() )
            {
                nbSurCase++;
                if ( j < i ) premier = false;   // déjà compté avec un cadeau précédent
            }
        }
        if ( nbSurCase > 1 && premier )
        {
            QGraphicsSimpleTextItem * texte = scene->addSimpleText( "x" + QString::number(nbSurCase) );
            texte->setFont( QFont("Arial", 11, QFont::Bold) );
            texte->setBrush( Qt::white );
            texte->setPen( QPen(Qt::black, 1) );
            texte->setPos( m_cadeaux[i].position().x() * TAILLE_CASE + 26,
                           m_cadeaux[i].position().y() * TAILLE_CASE + 30 );
        }
    }

    for ( const Lutin & lutin : m_lutins )
        lutin.dessiner( scene );

    m_pereNoel.dessiner( scene );
}
