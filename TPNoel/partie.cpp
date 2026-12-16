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
    * \Brief Constructeur : prépare une nouvelle partie au niveau 1.
*/
Partie::Partie()
    : m_tempsRestant( 0 ),
      m_etat( EnCours )
{
    recommencer();
}

/** -----------------------------------------------------------
    * \Brief Nouvelle partie : retour au niveau 1, 3 vies, hotte vide, compteurs à 0.
*/
void Partie::recommencer()
{
    m_pereNoel.reset( m_traineau.position() );   // 3 vies, 0 pas
    chargerNiveau( 1 );
}

/** -----------------------------------------------------------
    * \Brief Passe au niveau suivant (seulement quand le niveau est réussi).
    * Les vies et les pas sont conservés.
*/
void Partie::passerNiveauSuivant()
{
    if ( m_etat == NiveauReussi )
        chargerNiveau( m_niveau.numero() + 1 );
}

/** -----------------------------------------------------------
    * \Brief Crée les objets du niveau demandé : cadeaux, lutins, bonus, chronomètre.
    * \param numero Le numéro du niveau.
*/
void Partie::chargerNiveau( int numero )
{
    m_niveau = Niveau( numero );

    m_traineau.reset();
    m_pereNoel.preparerNiveau( m_traineau.position() );   // garde vies et pas

    m_cadeaux.clear();
    for ( const QPoint & depart : m_niveau.departsCadeaux() )
        m_cadeaux.append( Cadeau(depart) );

    m_lutins.clear();
    for ( const QLine & parcours : m_niveau.parcoursLutins() )
        m_lutins.append( Lutin(parcours.p1(), parcours.p2()) );

    m_bonus.clear();
    for ( const QPoint & position : m_niveau.positionsGrandesHottes() )
        m_bonus.append( Bonus(position, Bonus::GrandeHotte) );
    for ( const QPoint & position : m_niveau.positionsCookies() )
        m_bonus.append( Bonus(position, Bonus::Cookie) );

    m_tempsRestant = m_niveau.dureeSecondes();
    m_etat = EnCours;
}

/** -----------------------------------------------------------
    * \Brief Met en pause ou reprend la partie (sans effet dans les autres états).
*/
void Partie::basculerPause()
{
    if ( m_etat == EnCours )
        m_etat = EnPause;
    else if ( m_etat == EnPause )
        m_etat = EnCours;
}

/** -----------------------------------------------------------
    * \Brief Indique si une case est accessible : dans la grille et sans sapin.
    * \param caseGrille La case à tester.
*/
bool Partie::estCaseLibre( const QPoint & caseGrille ) const
{
    return Utilitaire::estDansGrille( caseGrille ) && ! m_niveau.estObstacle( caseGrille );
}

/** -----------------------------------------------------------
    * \Brief Déplace le Père Noël d'une case (appelé par les flèches du clavier).
    * \param dx Le déplacement en colonnes.
    * \param dy Le déplacement en lignes.
*/
void Partie::deplacerPereNoel( int dx, int dy )
{
    if ( m_etat != EnCours )
        return;     // en pause ou niveau fini : le joueur ne bouge pas

    QPoint destination = m_pereNoel.position() + QPoint( dx, dy );
    if ( ! estCaseLibre(destination) )
        return;     // bord ou sapin : on ne bouge pas

    m_pereNoel.deplacer( dx, dy );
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
    {
        if ( ! cadeau.estSurTerrain() )
            continue;   // un cadeau ramassé ne bouge plus

        // le cadeau choisit, la partie vérifie que la case est autorisée
        QPoint destination = cadeau.destinationAuHasard();
        if ( estCaseLibre(destination) && destination != m_traineau.position() )
            cadeau.allerA( destination );
    }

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
    * \Brief Le chronomètre perd une seconde (appelé chaque seconde).
    * À zéro, la mission est ratée : la partie est perdue.
*/
void Partie::decompterSeconde()
{
    if ( m_etat != EnCours )
        return;     // en pause, le temps est arrêté

    if ( m_tempsRestant > 0 )
        m_tempsRestant--;

    if ( m_tempsRestant == 0 )
        m_etat = Perdue;
}

/** -----------------------------------------------------------
    * \Brief Applique les règles après chaque mouvement :
    * 1) contact avec un lutin, 2) bonus, 3) ramassage des cadeaux, 4) arrivée au traîneau.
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

    // 2) un bonus ? (avant les cadeaux, pour profiter tout de suite de la grande hotte)
    for ( Bonus & bonus : m_bonus )
    {
        if ( bonus.estPresent() && bonus.position() == ici )
            ramasserBonus( bonus );
    }

    // 3) des cadeaux sur la même case ? (plusieurs possibles)
    for ( Cadeau & cadeau : m_cadeaux )
    {
        if ( cadeau.estSurTerrain() && cadeau.position() == ici && ! m_pereNoel.hottePleine() )
        {
            cadeau.ramasser();
            m_pereNoel.mettreDansHotte();
        }
    }

    // 4) sur le traîneau ? dépôt automatique
    if ( ici == m_traineau.position() )
        deposerHotte();
}

/** -----------------------------------------------------------
    * \Brief Applique l'effet d'un bonus sur lequel le Père Noël arrive.
    * - Grande hotte : la hotte passe à CAPACITE_HOTTE_BONUS places.
    * - Cookie : une vie en plus s'il en manque une ; sinon le cookie reste sur la grille.
    * \param bonus Le bonus touché.
*/
void Partie::ramasserBonus( Bonus & bonus )
{
    if ( bonus.type() == Bonus::GrandeHotte )
    {
        bonus.ramasser();
        m_pereNoel.agrandirHotte( CAPACITE_HOTTE_BONUS );
    }
    else if ( bonus.type() == Bonus::Cookie && m_pereNoel.nbVies() < NB_VIES )
    {
        bonus.ramasser();
        m_pereNoel.gagnerVie();
    }
}

/** -----------------------------------------------------------
    * \Brief Vide la hotte dans le traîneau et teste si la mission est remplie.
*/
void Partie::deposerHotte()
{
    m_traineau.deposer( m_pereNoel.viderHotte() );

    for ( Cadeau & cadeau : m_cadeaux )
    {
        if ( cadeau.etat() == Cadeau::DansHotte )
            cadeau.deposer();
    }

    if ( m_traineau.nbCadeauxDeposes() == nbCadeauxMission() )
    {
        if ( m_niveau.numero() < NB_NIVEAUX )
            m_etat = NiveauReussi;      // on attend que le joueur passe au suivant
        else
            m_etat = Gagnee;            // dernier niveau réussi : victoire
    }
}

/** -----------------------------------------------------------
    * \Brief Le Père Noël touche un lutin : une vie en moins.
    * S'il reste des vies, il retourne au traîneau et, selon HOTTE_PERDUE_AU_CONTACT :
    * - true  : les cadeaux de sa hotte retombent sur la case où il a été touché ;
    * - false : ils sont déposés dans le traîneau (règle du cahier des charges).
    * Les cadeaux déjà dans le traîneau sont toujours gardés.
    * S'il n'a plus de vie : défaite.
*/
void Partie::toucherParLutin()
{
    m_pereNoel.perdreVie();

    if ( m_pereNoel.nbVies() == 0 )
    {
        m_etat = Perdue;
        return;
    }

    if ( HOTTE_PERDUE_AU_CONTACT )
    {
        QPoint lieuDuContact = m_pereNoel.position();
        m_pereNoel.viderHotte();                    // la hotte est vide...
        for ( Cadeau & cadeau : m_cadeaux )
        {
            if ( cadeau.etat() == Cadeau::DansHotte )
                cadeau.retomber( lieuDuContact );   // ...ses cadeaux retombent sur la grille
        }
        m_pereNoel.placer( m_traineau.position() );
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
    * \Brief Retourne le numéro du niveau en cours.
*/
int Partie::numeroNiveau() const
{
    return m_niveau.numero();
}

/** -----------------------------------------------------------
    * \Brief Retourne le temps restant, en secondes.
*/
int Partie::tempsRestant() const
{
    return m_tempsRestant;
}

/** -----------------------------------------------------------
    * \Brief Indique si la partie est perdue à cause du temps.
*/
bool Partie::tempsEcoule() const
{
    return m_etat == Perdue && m_tempsRestant == 0;
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux dans la hotte.
*/
int Partie::nbCadeauxHotte() const
{
    return m_pereNoel.nbCadeauxHotte();
}

/** -----------------------------------------------------------
    * \Brief Retourne la capacité de la hotte (3, ou 5 avec le bonus).
*/
int Partie::capaciteHotte() const
{
    return m_pereNoel.capaciteHotte();
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux déposés dans le traîneau.
*/
int Partie::nbCadeauxDeposes() const
{
    return m_traineau.nbCadeauxDeposes();
}

/** -----------------------------------------------------------
    * \Brief Retourne le nombre de cadeaux à rapporter dans ce niveau (la mission).
*/
int Partie::nbCadeauxMission() const
{
    return m_cadeaux.size();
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

    // 2) les chemins des lutins, les sapins
    for ( const Lutin & lutin : m_lutins )
        lutin.dessinerParcours( scene );

    for ( const QPoint & sapin : m_niveau.obstacles() )
        Utilitaire::dessinerCase( scene, "sapin.png", sapin );

    // 3) le traîneau, les bonus, les cadeaux, les lutins, puis le Père Noël au-dessus
    m_traineau.dessiner( scene );

    for ( const Bonus & bonus : m_bonus )
        bonus.dessiner( scene );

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
