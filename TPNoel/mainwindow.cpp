/**
 * \file mainwindow.cpp
 * \brief Fichier d'implémentation de la classe mainwindow.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "defines.h"
#include "utilitaire.h"

#include <QBrush>
#include <QFont>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QKeyEvent>

/** -----------------------------------------------------------
    * \Brief Constructeur de la classe MainWindow.
    * \param parent Un pointeur sur l'objet parent.
*/
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_ui(new Ui::MainWindow)
{
    setFocusPolicy(Qt::StrongFocus);

    m_ui->setupUi(this);

    // la scène du terrain fait exactement la taille de la grille : 15 x 48 = 720, 10 x 48 = 480
    QGraphicsScene* scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, NB_COLONNES * TAILLE_CASE, NB_LIGNES * TAILLE_CASE);
    m_ui->graphicsView->setScene(scene);

    // la scène de la barre d'informations (coeurs, hotte, traîneau)
    QGraphicsScene* sceneInfos = new QGraphicsScene(this);
    sceneInfos->setSceneRect(0, 0, NB_COLONNES * TAILLE_CASE, 56);
    m_ui->graphicsViewInfos->setScene(sceneInfos);

    // les minuteries appellent nos méthodes à intervalle régulier
    connect(&m_timerCadeaux, SIGNAL(timeout()), this, SLOT(tempsCadeaux()));
    connect(&m_timerLutins, SIGNAL(timeout()), this, SLOT(tempsLutins()));
    connect(&m_timerChrono, SIGNAL(timeout()), this, SLOT(tempsChrono()));
}

/** -----------------------------------------------------------
    * \Brief Destructeur de la classe MainWindow.
*/
MainWindow::~MainWindow()
{
    delete m_ui;
}

/** -----------------------------------------------------------
    * \Brief Commence une partie.
*/
void MainWindow::demarrer()
{
    // toutes les touches arrivent à la fenêtre (et pas aux boutons)
    this->grabKeyboard();

    m_timerCadeaux.start(DELAI_CADEAUX_MS);
    m_timerLutins.start(DELAI_LUTINS_MS);
    m_timerChrono.start(DELAI_CHRONO_MS);
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Gestion de l'événement "Appui sur une touche".
    * \param event Pointeur sur l'événement survenu.
*/
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    switch ( event->key() )
    {
    case Qt::Key_Left:  m_partie.deplacerPereNoel(-1, 0); break;
    case Qt::Key_Right: m_partie.deplacerPereNoel( 1, 0); break;
    case Qt::Key_Up:    m_partie.deplacerPereNoel( 0,-1); break;
    case Qt::Key_Down:  m_partie.deplacerPereNoel( 0, 1); break;
    case Qt::Key_Space:
        if ( ! event->isAutoRepeat() )      // touche maintenue : on ne bascule qu'une fois
            actionPause();
        break;
    default:
        QMainWindow::keyPressEvent(event);
        return;
    }
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Espace ou bouton Pause : pause / reprise,
    * ou passage au niveau suivant si le niveau est réussi.
*/
void MainWindow::actionPause()
{
    if ( m_partie.etat() == Partie::NiveauReussi )
        m_partie.passerNiveauSuivant();
    else
        m_partie.basculerPause();
}

/** -----------------------------------------------------------
    * \Brief Clic sur le bouton Pause / Reprendre / Niveau suivant.
*/
void MainWindow::on_pushButtonPause_clicked()
{
    actionPause();
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Clic sur le bouton Recommencer.
*/
void MainWindow::on_pushButtonRecommencer_clicked()
{
    m_partie.recommencer();
    // on relance les minuteries pour repartir d'un temps "propre"
    m_timerCadeaux.start(DELAI_CADEAUX_MS);
    m_timerLutins.start(DELAI_LUTINS_MS);
    m_timerChrono.start(DELAI_CHRONO_MS);
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Appelée chaque seconde : les cadeaux bougent.
*/
void MainWindow::tempsCadeaux()
{
    m_partie.deplacerCadeaux();
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Appelée toutes les 0,5 s : les lutins bougent.
*/
void MainWindow::tempsLutins()
{
    m_partie.deplacerLutins();
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Appelée chaque seconde : le chronomètre de la mission diminue.
*/
void MainWindow::tempsChrono()
{
    m_partie.decompterSeconde();
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Dessine la barre d'informations avec des icônes :
    * les vies (coeurs), la hotte (places pleines / vides) et le traîneau (cadeaux déposés).
    * Une icône pâle = vie perdue, place vide ou cadeau pas encore déposé.
*/
void MainWindow::dessinerInfos()
{
    QGraphicsScene * scene = m_ui->graphicsViewInfos->scene();
    scene->clear();

    const int taille = 28;      // taille d'une icône en pixels
    const int ecart = 32;       // distance entre deux icônes
    const int yIcones = 22;

    QFont police("Arial", 9, QFont::Bold);

    // les vies : un coeur par vie, pâle si perdue
    QGraphicsSimpleTextItem * titre = scene->addSimpleText("Vies", police);
    titre->setBrush(Qt::white);
    titre->setPos(10, 2);
    for ( int i = 0; i < NB_VIES; i++ )
        Utilitaire::dessinerIcone(scene, "coeur.png", 10 + i * ecart, yIcones, taille,
                                  i < m_partie.nbVies());

    // la hotte : une place par cadeau possible (3, ou 5 avec le bonus)
    titre = scene->addSimpleText("Hotte", police);
    titre->setBrush(Qt::white);
    titre->setPos(130, 2);
    for ( int i = 0; i < m_partie.capaciteHotte(); i++ )
        Utilitaire::dessinerIcone(scene, "cadeau.png", 130 + i * ecart, yIcones, taille,
                                  i < m_partie.nbCadeauxHotte());

    // le traîneau : un cadeau par cadeau de la mission, allumé s'il est déposé
    // (jusqu'à 14 cadeaux : on resserre les icônes pour qu'elles tiennent dans la largeur)
    titre = scene->addSimpleText("Traîneau", police);
    titre->setBrush(Qt::white);
    titre->setPos(315, 2);
    int nbMission = m_partie.nbCadeauxMission();
    int ecartTraineau = qMin( ecart, (int(scene->width()) - 315 - 8) / qMax(1, nbMission) );
    for ( int i = 0; i < nbMission; i++ )
        Utilitaire::dessinerIcone(scene, "cadeau.png", 315 + i * ecartTraineau, yIcones,
                                  qMin(taille, ecartTraineau - 2), i < m_partie.nbCadeauxDeposes());
}

/** -----------------------------------------------------------
    * \Brief Redessine le terrain, la barre d'informations, les compteurs et le message.
*/
void MainWindow::rafraichir()
{
    // 1) les compteurs texte et les icônes
    m_ui->labelNiveau->setText( QString("Niveau %1/%2").arg(m_partie.numeroNiveau()).arg(NB_NIVEAUX) );
    m_ui->labelTemps->setText( QString("Temps : %1 s").arg(m_partie.tempsRestant()) );
    m_ui->labelPas->setText( QString("Pas : %1").arg(m_partie.nbPas()) );
    dessinerInfos();

    // 2) le terrain
    QGraphicsScene * scene = m_ui->graphicsView->scene();
    scene->clear();
    m_partie.dessiner(scene);

    // 3) le message selon l'état de la partie
    QString message;
    QString bandeau;        // grand texte affiché sur le terrain
    QString sousTitre;      // petit texte sous le bandeau
    QString textePause = "Pause";
    switch ( m_partie.etat() )
    {
    case Partie::EnCours:
        message = QString("Mission : rapporter %1 cadeaux au traîneau  -  Flèches : se déplacer  -  Espace : pause")
                      .arg(m_partie.nbCadeauxMission());
        break;
    case Partie::EnPause:
        message = "Partie en pause  -  Espace ou bouton pour reprendre";
        bandeau = "PAUSE";
        textePause = "Reprendre";
        break;
    case Partie::NiveauReussi:
        message = "Mission accomplie !  -  Espace ou bouton pour le niveau suivant";
        bandeau = QString("NIVEAU %1 RÉUSSI").arg(m_partie.numeroNiveau());
        sousTitre = "Espace : niveau suivant";
        textePause = "Niveau suivant";
        break;
    case Partie::Gagnee:
        message = "Victoire ! Tous les niveaux sont terminés.";
        bandeau = "GAGNÉ !";
        sousTitre = QString("en %1 pas").arg(m_partie.nbPas());
        break;
    case Partie::Perdue:
        if ( m_partie.tempsEcoule() )
        {
            message = "Défaite... Le temps est écoulé.";
            sousTitre = "Temps écoulé";
        }
        else
        {
            message = "Défaite... Les lutins ont eu le Père Noël.";
            sousTitre = "Plus de vies";
        }
        bandeau = "PERDU";
        break;
    }
    m_ui->labelMessage->setText( message );
    m_ui->pushButtonPause->setText( textePause );
    m_ui->pushButtonPause->setEnabled( m_partie.etat() != Partie::Gagnee && m_partie.etat() != Partie::Perdue );

    if ( ! bandeau.isEmpty() )
    {
        // voile sombre + grand texte au centre
        scene->addRect( scene->sceneRect(), Qt::NoPen, QBrush(QColor(0, 0, 0, 140)) );
        QGraphicsSimpleTextItem * texte = scene->addSimpleText( bandeau );
        texte->setFont( QFont("Arial", 40, QFont::Bold) );
        texte->setBrush( QColor(245, 195, 50) );
        QRectF taille = texte->boundingRect();
        texte->setPos( (scene->width() - taille.width()) / 2, (scene->height() - taille.height()) / 2 - 20 );

        if ( ! sousTitre.isEmpty() )
        {
            QGraphicsSimpleTextItem * petit = scene->addSimpleText( sousTitre );
            petit->setFont( QFont("Arial", 18, QFont::Bold) );
            petit->setBrush( Qt::white );
            QRectF taillePetit = petit->boundingRect();
            petit->setPos( (scene->width() - taillePetit.width()) / 2, (scene->height() + taille.height()) / 2 - 10 );
        }
    }
}
