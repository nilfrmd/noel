/**
 * \file utilitaire.h
 * \brief Fichier de déclaration de la classe utilitaire.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#ifndef UTILITAIRE_H
#define UTILITAIRE_H

#include <QGraphicsScene>
#include <QPixmap>
#include <QPoint>
#include <QString>

/** -----------------------------------------------------------
    * \Class Utilitaire
    * \Brief Déclaration de la classe Utilitaire regroupant les méthodes utiles à l'application.
*/
class Utilitaire
{
public:
    // Constructeur
    Utilitaire();

    // Méthodes statiques accessibles sans instanciation de la classe utilitaire
    static QString relativeFileName( QString fileName );
    static bool estDansGrille( const QPoint & caseGrille );
    static void dessinerCase( QGraphicsScene * scene, const QString & nomImage,
                              const QPoint & caseGrille );

private:
    static QPixmap image( const QString & nomImage );
};

#endif // UTILITAIRE_H
