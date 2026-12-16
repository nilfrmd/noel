/**
 * \file utilitaire.cpp
 * \brief Fichier d'implémentation de la classe utilitaire.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#include "utilitaire.h"
#include "defines.h"

#include <QColor>
#include <QDebug>
#include <QGraphicsPixmapItem>
#include <QMap>

/** -----------------------------------------------------------
    * \Brief Constructeur par défaut de la classe Utilitaire.
*/
Utilitaire::Utilitaire()
{

}

/** -----------------------------------------------------------
    * \Brief Retourne le chemin relatif du fichier donné en paramètre.
    * \param filename Le nom du fichier demandé.
    * \return Le chemin relatif du fichier demandé.
*/
QString Utilitaire::relativeFileName( QString fileName )
{
    return QString( APPLICATION_DIR ).append(fileName);
}

/** -----------------------------------------------------------
    * \Brief Indique si une case est à l'intérieur de la grille 15 x 10.
    * \param caseGrille La case à tester (x = colonne, y = ligne).
    * \return true si la case est dans le terrain.
*/
bool Utilitaire::estDansGrille( const QPoint & caseGrille )
{
    return caseGrille.x() >= 0 && caseGrille.x() < NB_COLONNES
        && caseGrille.y() >= 0 && caseGrille.y() < NB_LIGNES;
}

/** -----------------------------------------------------------
    * \Brief Dessine une image sur une case de la grille.
    * \param scene La scène dans laquelle dessiner.
    * \param nomImage Le nom du fichier image, par exemple "cadeau.png".
    * \param caseGrille La case où dessiner (x = colonne, y = ligne).
*/
void Utilitaire::dessinerCase( QGraphicsScene * scene, const QString & nomImage,
                               const QPoint & caseGrille )
{
    QGraphicsPixmapItem * item = scene->addPixmap( image(nomImage) );
    // passage case -> pixels : on multiplie par la taille d'une case
    item->setOffset( caseGrille.x() * TAILLE_CASE, caseGrille.y() * TAILLE_CASE );
}

/** -----------------------------------------------------------
    * \Brief Dessine une petite icône (barre d'informations : coeurs, cadeaux...).
    * \param scene La scène dans laquelle dessiner.
    * \param nomImage Le nom du fichier image, par exemple "coeur.png".
    * \param x Position horizontale en pixels.
    * \param y Position verticale en pixels.
    * \param taille Taille de l'icône en pixels.
    * \param allumee true : icône normale ; false : icône pâle (vie perdue, place vide...).
*/
void Utilitaire::dessinerIcone( QGraphicsScene * scene, const QString & nomImage,
                                int x, int y, int taille, bool allumee )
{
    QGraphicsPixmapItem * item = scene->addPixmap( image(nomImage).scaled(taille, taille) );
    item->setOffset( x, y );
    if ( ! allumee )
        item->setOpacity( 0.25 );   // presque transparente
}

/** -----------------------------------------------------------
    * \Brief Retourne l'image demandée.
    * Chaque image n'est lue sur le disque qu'une seule fois puis gardée en mémoire.
    * Si le fichier est introuvable (APPLICATION_DIR mal réglé), on renvoie
    * un carré de couleur pour que le jeu reste jouable.
    * \param nomImage Le nom du fichier image dans le dossier images.
    * \return L'image à la taille d'une case.
*/
QPixmap Utilitaire::image( const QString & nomImage )
{
    // "static" : la mémoire des images est conservée entre deux appels
    static QMap<QString, QPixmap> images;

    if ( ! images.contains(nomImage) )
    {
        QString chemin = relativeFileName( "images/" + nomImage );
        QPixmap pixmap( chemin );

        if ( pixmap.isNull() )
        {
            qWarning() << "Image introuvable :" << chemin
                       << "-> verifier APPLICATION_DIR dans defines.h";
            pixmap = QPixmap( TAILLE_CASE, TAILLE_CASE );
            QColor couleur = Qt::magenta;
            if ( nomImage == "pere_noel.png" ) couleur = Qt::red;
            else if ( nomImage == "cadeau.png" ) couleur = Qt::blue;
            else if ( nomImage == "lutin.png" ) couleur = Qt::darkGreen;
            else if ( nomImage == "traineau.png" ) couleur = QColor(120, 75, 35);
            else if ( nomImage == "neige.png" ) couleur = QColor(232, 240, 248);
            else if ( nomImage == "chemin.png" ) couleur = QColor(196, 210, 226);
            else if ( nomImage == "sapin.png" ) couleur = QColor(25, 105, 45);
            else if ( nomImage == "bonus_hotte.png" ) couleur = Qt::yellow;
            else if ( nomImage == "coeur.png" ) couleur = Qt::red;
            else if ( nomImage == "cookie.png" ) couleur = QColor(218, 165, 95);
            pixmap.fill( couleur );
        }
        else
        {
            // mise à la taille d'une case, sans lissage (style pixel)
            pixmap = pixmap.scaled( TAILLE_CASE, TAILLE_CASE );
        }

        images.insert( nomImage, pixmap );
    }

    return images.value( nomImage );
}
