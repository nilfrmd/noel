/**
 * \file mainwindow.h
 * \brief Fichier de déclaration de la classe mainwindow.
 * \author Sébastien Angibaud (projet fourni), complété pour le TP5
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "partie.h"

#include <QMainWindow>
#include <QTimer>

namespace Ui {
class MainWindow;
}

/** -----------------------------------------------------------
    * \Class MainWindow
    * \Brief La fenêtre : reçoit le clavier, les boutons et les minuteries,
    * transmet à la Partie, puis affiche le résultat.
*/
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // constructeur et destructeur
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void demarrer();

protected:
    // gestion des événements clavier
    void keyPressEvent(QKeyEvent *event);

private slots:
    // gestion des événements des composants de la fenêtre
    void on_pushButtonPause_clicked();
    void on_pushButtonRecommencer_clicked();

    // appelées par les minuteries
    void tempsCadeaux();
    void tempsLutins();
    void tempsChrono();

private:
    void actionPause();
    void rafraichir();
    void dessinerInfos();

    // Déclaration des variables membres
    /** \brief Un pointeur sur un Ui::MainWindows correspondant à l'ensemble de la fenêtre. */
    Ui::MainWindow *m_ui;

    /** \brief La partie en cours (le modèle du jeu). */
    Partie m_partie;

    /** \brief Minuterie des cadeaux : toutes les 1 s. */
    QTimer m_timerCadeaux;

    /** \brief Minuterie des lutins : toutes les 0,5 s. */
    QTimer m_timerLutins;

    /** \brief Minuterie du chronomètre de la mission : toutes les 1 s. */
    QTimer m_timerChrono;
};

#endif // MAINWINDOW_H
