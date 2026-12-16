/**
 * \file mainwindow.cpp
 * \brief Fichier d'implémentation de la classe mainwindow.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "defines.h"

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

    // la scène fait exactement la taille de la grille : 15 x 48 = 720, 10 x 48 = 480
    QGraphicsScene* scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, NB_COLONNES * TAILLE_CASE, NB_LIGNES * TAILLE_CASE);
    m_ui->graphicsView->setScene(scene);

    // les minuteries appellent nos méthodes à intervalle régulier
    connect(&m_timerCadeaux, SIGNAL(timeout()), this, SLOT(tempsCadeaux()));
    connect(&m_timerLutins, SIGNAL(timeout()), this, SLOT(tempsLutins()));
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
            m_partie.basculerPause();
        break;
    default:
        QMainWindow::keyPressEvent(event);
        return;
    }
    rafraichir();
}

/** -----------------------------------------------------------
    * \Brief Clic sur le bouton Pause / Reprendre.
*/
void MainWindow::on_pushButtonPause_clicked()
{
    m_partie.basculerPause();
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
    * \Brief Redessine le terrain et met à jour les compteurs et le message.
*/
void MainWindow::rafraichir()
{
    // 1) les compteurs
    m_ui->labelHotte->setText( QString("Hotte : %1/%2").arg(m_partie.nbCadeauxHotte()).arg(CAPACITE_HOTTE) );
    m_ui->labelDeposes->setText( QString("Déposés : %1/%2").arg(m_partie.nbCadeauxDeposes()).arg(NB_CADEAUX) );
    m_ui->labelVies->setText( QString("Vies : %1/%2").arg(m_partie.nbVies()).arg(NB_VIES) );
    m_ui->labelPas->setText( QString("Pas : %1").arg(m_partie.nbPas()) );

    // 2) le terrain
    QGraphicsScene * scene = m_ui->graphicsView->scene();
    scene->clear();
    m_partie.dessiner(scene);

    // 3) le message selon l'état de la partie
    QString message;
    QString bandeau;    // grand texte affiché sur le terrain
    switch ( m_partie.etat() )
    {
    case Partie::EnCours:
        message = "Flèches : se déplacer  -  Espace : pause";
        break;
    case Partie::EnPause:
        message = "Partie en pause  -  Espace ou bouton pour reprendre";
        bandeau = "PAUSE";
        break;
    case Partie::Gagnee:
        message = "Victoire ! Les 9 cadeaux sont dans le traîneau.";
        bandeau = "GAGNÉ !";
        break;
    case Partie::Perdue:
        message = "Défaite... Les lutins ont eu le Père Noël.";
        bandeau = "PERDU";
        break;
    }
    m_ui->labelMessage->setText( message );
    m_ui->pushButtonPause->setText( m_partie.etat() == Partie::EnPause ? "Reprendre" : "Pause" );
    m_ui->pushButtonPause->setEnabled( m_partie.etat() == Partie::EnCours || m_partie.etat() == Partie::EnPause );

    if ( ! bandeau.isEmpty() )
    {
        // voile sombre + grand texte au centre
        scene->addRect( scene->sceneRect(), Qt::NoPen, QBrush(QColor(0, 0, 0, 140)) );
        QGraphicsSimpleTextItem * texte = scene->addSimpleText( bandeau );
        texte->setFont( QFont("Arial", 48, QFont::Bold) );
        texte->setBrush( QColor(245, 195, 50) );
        QRectF taille = texte->boundingRect();
        texte->setPos( (scene->width() - taille.width()) / 2, (scene->height() - taille.height()) / 2 );
    }
}
