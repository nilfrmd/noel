/**
 * \file main.cpp
 * \brief Fichier d'implémentation de la méthode principale du programme.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#include "mainwindow.h"
#include "utilitaire.h"

#include <QApplication>
#include <QFile>

/** -----------------------------------------------------------
    * \Brief Méthode principale du programme.
*/
int main(int argc, char *argv[])
{
    // gestion de la feuille de style
    QFile File( Utilitaire::relativeFileName("stylesheet.qss") );
    File.open(QFile::ReadOnly);
    QString StyleSheet = QLatin1String(File.readAll());

    // création et paramétrage de l'application
    QApplication a(argc, argv);

    QCoreApplication::setOrganizationName("TpCiel");
    QCoreApplication::setOrganizationDomain("TpCiel.com");
    QCoreApplication::setApplicationName("TPNoel");

    a.setStyleSheet(StyleSheet);

    // Création de la fenêtre principale
    MainWindow w;
    w.show();
    w.demarrer();

    // exécution de l'application
    return a.exec();
}
