#-------------------------------------------------
#
# TP5 - La hotte du Père Noël (Qt 5)
# Projet créé à partir du projet fourni TPNoel.
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = TPNoel
TEMPLATE = app

# nullptr, boucles "for ( x : liste )" : C++11 obligatoire (utile sur les anciens Qt 5)
CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
        main.cpp \
        mainwindow.cpp \
        utilitaire.cpp \
        partie.cpp \
        perenoel.cpp \
        cadeau.cpp \
        traineau.cpp \
        lutin.cpp \
        niveau.cpp \
        bonus.cpp

HEADERS += \
        mainwindow.h \
        defines.h \
        utilitaire.h \
        partie.h \
        perenoel.h \
        cadeau.h \
        traineau.h \
        lutin.h \
        niveau.h \
        bonus.h

FORMS += \
        mainwindow.ui

DISTFILES += \
    stylesheet.qss \
    images/pere_noel.png \
    images/cadeau.png \
    images/lutin.png \
    images/traineau.png \
    images/neige.png \
    images/chemin.png \
    images/sapin.png \
    images/bonus_hotte.png \
    images/coeur.png \
    images/cookie.png
