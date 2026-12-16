# TP5 – La hotte du Père Noël (C++ / Qt 5)

Le Père Noël a perdu ses 9 cadeaux. Il doit les ramasser (3 au maximum dans la hotte)
et les rapporter à son traîneau, en évitant 2 lutins qui patrouillent.

![Le jeu](docs/capture_jeu.png)

Ce document explique **étape par étape** comment le jeu a été construit, pour que
chaque membre du binôme puisse expliquer le code à l'oral.

---

## Sommaire

0. [Ouvrir et lancer le projet](#0-ouvrir-et-lancer-le-projet)
1. [Lire le cahier des charges et en tirer les règles](#1-lire-le-cahier-des-charges)
2. [Du croquis aux classes](#2-du-croquis-aux-classes)
3. [Les constantes (`defines.h`)](#3-les-constantes-definesh)
4. [L'outil de dessin (`Utilitaire`)](#4-loutil-de-dessin-utilitaire)
5. [Les 4 objets du jeu : `Traineau`, `Cadeau`, `Lutin`, `PereNoel`](#5-les-4-objets-du-jeu)
6. [Les règles : la classe `Partie`](#6-les-règles--la-classe-partie)
7. [La fenêtre : `MainWindow` (clavier, minuteries, affichage)](#7-la-fenêtre--mainwindow)
8. [Les graphismes pixel-art](#8-les-graphismes-pixel-art)
9. [Tests à faire (tableau du TP)](#9-tests-à-faire-tableau-du-tp)
10. [Croquis initial et modèle final : ce qui a changé](#10-croquis-initial-et-modèle-final--ce-qui-a-changé)
11. [Pour aller plus loin](#11-pour-aller-plus-loin)

---

## 0. Ouvrir et lancer le projet

1. Ouvrir `TPNoel/TPNoel.pro` dans Qt Creator, choisir le kit Qt 5, puis **Exécuter**.
2. **Si les images ne s'affichent pas** (carrés de couleur à la place), c'est le chemin
   `APPLICATION_DIR` dans `defines.h` qui ne correspond pas à votre dossier de build :

   | Où est le dossier de build ? | Valeur à mettre |
   |---|---|
   | À côté du projet : `build-TPNoel-Desktop...` (Qt 5, cas habituel) | `#define APPLICATION_DIR "../TPNoel/"` |
   | Dans le projet : `TPNoel/build/Desktop.../` (Qt 6) | `#define APPLICATION_DIR "../../"` |

   ⚠️ Le nom du dossier doit correspondre : le projet s'appelle `TPNoel` (sans tréma).
   Si vous le renommez, changez aussi `APPLICATION_DIR`.
   Le jeu reste jouable même si les images ne sont pas trouvées (carrés de couleur),
   et un message dans la console indique le chemin essayé.

**Commandes** : flèches = se déplacer, Espace (ou bouton) = pause / reprise, bouton *Recommencer*.

---

## 1. Lire le cahier des charges

Avant d'écrire du code, on transforme le tableau du TP en règles précises :

| Règle | Traduction dans le code |
|---|---|
| Grille 15 × 10, départ sur le traîneau en bas à gauche | `NB_COLONNES = 15`, `NB_LIGNES = 10`, traîneau en `(0, 9)` |
| Flèches = 1 case, sans sortir | `PereNoel::deplacer()` refuse une case hors grille |
| Chaque seconde, les cadeaux tentent 1 pas au hasard (pas dehors, pas sur le traîneau) | `QTimer` 1000 ms → `Partie::deplacerCadeaux()` → `Cadeau::deplacerAuHasard()` |
| Ramassage au contact, même si le Père Noël est immobile ; hotte max 3 | `Partie::verifierContacts()` appelée après **chaque** mouvement (joueur, cadeaux, lutins) |
| Traîneau = dépôt automatique de la hotte | `Partie::deposerHotte()` |
| 2 lutins, 1 case toutes les 0,5 s, demi-tour au bout | `QTimer` 500 ms → `Lutin::avancer()` |
| Contact lutin = -1 vie, retour au traîneau + dépôt | `Partie::toucherParLutin()` |
| Victoire à 9 déposés, défaite à 0 vie, tout s'arrête | `m_etat = Gagnee / Perdue`, et plus rien ne bouge si l'état n'est pas `EnCours` |
| Pause / reprise | `Partie::basculerPause()` |
| Recommencer | `Partie::recommencer()` remet tout à l'état de départ |

---

## 2. Du croquis aux classes

On garde l'idée du croquis : **un objet du jeu = une classe**, et une classe `Partie`
qui les rassemble. `MainWindow` ne fait que l'affichage et la réception des événements.

| Classe | Responsabilité (ce qu'elle sait / fait) | Attributs |
|---|---|---|
| `PereNoel` | Le joueur : il bouge, remplit/vide sa hotte, perd des vies, compte ses pas | `m_position`, `m_nbCadeauxHotte`, `m_nbVies`, `m_nbPas` |
| `Cadeau` | Bouge au hasard tant qu'il est sur le terrain, peut être ramassé | `m_positionDepart`, `m_position`, `m_surTerrain` |
| `Lutin` | Patrouille entre 2 cases et fait demi-tour | `m_debut`, `m_fin`, `m_position`, `m_direction` |
| `Traineau` | Lieu de départ et de dépôt, compte les cadeaux déposés | `m_position`, `m_nbCadeauxDeposes` |
| `Partie` | **Les règles** : contient tous les objets, vérifie les contacts, connaît l'état (en cours, pause, gagné, perdu) | `m_pereNoel`, `m_traineau`, `m_cadeaux` (9), `m_lutins` (2), `m_etat` |
| `MainWindow` | La fenêtre : clavier, boutons, 2 minuteries, affichage des compteurs et du terrain | `m_ui`, `m_partie`, `m_timerCadeaux`, `m_timerLutins` |
| `Utilitaire` | Outils communs (fourni) : chemin des fichiers, test « case dans la grille », dessin d'une case | — (méthodes `static`) |

### Diagramme de classes

```mermaid
classDiagram
    direction LR
    class MainWindow {
        -Ui::MainWindow* m_ui
        -Partie m_partie
        -QTimer m_timerCadeaux
        -QTimer m_timerLutins
        +demarrer()
        #keyPressEvent(event)
        -on_pushButtonPause_clicked()
        -on_pushButtonRecommencer_clicked()
        -tempsCadeaux()
        -tempsLutins()
        -rafraichir()
    }
    class Partie {
        -PereNoel m_pereNoel
        -Traineau m_traineau
        -QVector~Cadeau~ m_cadeaux
        -QVector~Lutin~ m_lutins
        -Etat m_etat
        +recommencer()
        +basculerPause()
        +deplacerPereNoel(dx, dy)
        +deplacerCadeaux()
        +deplacerLutins()
        +etat() Etat
        +dessiner(scene)
        -verifierContacts()
        -deposerHotte()
        -toucherParLutin()
    }
    class PereNoel {
        -QPoint m_position
        -int m_nbCadeauxHotte
        -int m_nbVies
        -int m_nbPas
        +deplacer(dx, dy) bool
        +placer(caseGrille)
        +hottePleine() bool
        +mettreDansHotte()
        +viderHotte() int
        +perdreVie()
    }
    class Cadeau {
        -QPoint m_positionDepart
        -QPoint m_position
        -bool m_surTerrain
        +deplacerAuHasard(positionTraineau)
        +ramasser()
        +estSurTerrain() bool
    }
    class Lutin {
        -QPoint m_debut
        -QPoint m_fin
        -QPoint m_position
        -QPoint m_direction
        +avancer()
        -estSurParcours(caseGrille) bool
    }
    class Traineau {
        -QPoint m_position
        -int m_nbCadeauxDeposes
        +deposer(nbCadeaux)
        +nbCadeauxDeposes() int
    }
    MainWindow *-- "1" Partie
    Partie *-- "1" PereNoel
    Partie *-- "1" Traineau
    Partie *-- "9" Cadeau
    Partie *-- "2" Lutin
```

Toutes les relations sont des **compositions** (losange plein) : la `Partie` crée et
possède ses objets, qui disparaissent avec elle. Ce sont des attributs « par valeur »
(pas de pointeurs, donc pas de `new` / `delete` à gérer).

> **Pourquoi pas d'héritage ?** `PereNoel`, `Cadeau`, `Lutin` et `Traineau` ont tous une
> position et une méthode `dessiner()`. On *pourrait* créer une classe mère `ElementJeu`,
> mais le TP demande de ne pas ajouter d'héritage sans pouvoir l'expliquer : on commence
> simple. C'est une piste d'amélioration (voir §11).

---

## 3. Les constantes (`defines.h`)

Tous les nombres du cahier des charges sont regroupés au même endroit :

```cpp
const int NB_COLONNES = 15;
const int NB_LIGNES = 10;
const int TAILLE_CASE = 48;        // pixels
const int NB_CADEAUX = 9;
const int CAPACITE_HOTTE = 3;
const int NB_VIES = 3;
const int DELAI_CADEAUX_MS = 1000; // 1 s
const int DELAI_LUTINS_MS = 500;   // 0,5 s
```

Avantage : pour changer une règle (ex. hotte de 4), on ne modifie qu'une ligne.

**Coordonnées** : une position est un `QPoint` où `x` = colonne (0 à 14) et `y` = ligne
(0 à 9). La ligne 0 est en haut. Le traîneau est donc en `(0, 9)`.

---

## 4. L'outil de dessin (`Utilitaire`)

La classe fournie par le prof a été complétée par 3 méthodes `static` (appelables sans objet) :

- `estDansGrille(caseGrille)` : `true` si 0 ≤ x < 15 et 0 ≤ y < 10. Utilisée par le Père Noël et les cadeaux.
- `dessinerCase(scene, "cadeau.png", position)` : pose l'image sur la case.
  Passage case → pixels : `x * TAILLE_CASE`, `y * TAILLE_CASE`.
- `image(nom)` (privée) : charge l'image **une seule fois** (gardée dans une `static QMap`),
  car on redessine le terrain plusieurs fois par seconde. Si le fichier manque, renvoie un carré coloré.

Chaque objet se dessine lui-même, comme `Exemple::dessinerExemple()` du projet fourni :

```cpp
void Cadeau::dessiner( QGraphicsScene * scene ) const
{
    if ( m_surTerrain )
        Utilitaire::dessinerCase( scene, "cadeau.png", m_position );
}
```

---

## 5. Les 4 objets du jeu

### `Traineau` (le plus simple)
- Position fixe `(0, NB_LIGNES - 1)` donnée dans le constructeur.
- `deposer(n)` ajoute `n` au compteur `m_nbCadeauxDeposes`. `reset()` le remet à 0.

### `Cadeau`
- Retient sa case de départ (`m_positionDepart`) pour pouvoir **recommencer**.
- `m_surTerrain` passe à `false` quand il est ramassé : il **n'est plus dessiné et ne bouge plus**.
- `deplacerAuHasard(positionTraineau)` :
  ```cpp
  const QPoint directions[4] = { QPoint(1,0), QPoint(-1,0), QPoint(0,1), QPoint(0,-1) };
  int tirage = std::rand() % 4;   // reste de la division par 4 : 0, 1, 2 ou 3
  QPoint destination = m_position + directions[tirage];
  if ( Utilitaire::estDansGrille(destination) && destination != positionTraineau )
      m_position = destination;        // sinon : il reste sur place (la tentative échoue)
  ```
  `std::rand()` donne un nombre au hasard ; `std::srand(std::time(nullptr))` dans `main.cpp`
  change la suite à chaque lancement. (Pas de `QRandomGenerator` : il n'existe qu'à partir de Qt 5.10.)
  On passe la position du traîneau en paramètre : le cadeau n'a pas besoin de connaître tout le traîneau.

### `Lutin`
- Créé avec ses 2 extrémités : `Lutin(QPoint(1,3), QPoint(13,3))` = horizontal sur la ligne 3.
- `m_direction` vaut `(1,0)`, `(-1,0)`, `(0,1)` ou `(0,-1)`.
- `avancer()` : si la case suivante sort du parcours, on inverse la direction (**demi-tour**) :
  ```cpp
  QPoint suivante = m_position + m_direction;
  if ( ! estSurParcours(suivante) )
  {
      m_direction = -m_direction;          // demi-tour
      suivante = m_position + m_direction;
  }
  m_position = suivante;
  ```
  Résultat pour le lutin horizontal : 1, 2, …, 13, 12, …, 1, 2, …
- `dessinerParcours()` dessine la neige tassée (gris-bleu) pour que le joueur voie les chemins.

### `PereNoel`
- `deplacer(dx, dy)` renvoie `true` si le pas a eu lieu. Contre un bord : pas de mouvement **et pas de pas compté**.
- La hotte : `hottePleine()`, `mettreDansHotte()`, `viderHotte()` (renvoie le nombre vidé, pour le donner au traîneau).
- `perdreVie()`, `placer(case)` (téléportation au traîneau après un contact).

---

## 6. Les règles : la classe `Partie`

C'est **le cœur du jeu**. Elle possède tous les objets et un état :

```cpp
enum Etat { EnCours, EnPause, Gagnee, Perdue };
```

### Les 3 « déclencheurs »

| Qui appelle ? | Méthode | Ce qu'elle fait |
|---|---|---|
| Flèche du clavier | `deplacerPereNoel(dx, dy)` | déplace le joueur puis `verifierContacts()` |
| Minuterie 1 s | `deplacerCadeaux()` | chaque cadeau tente un pas, puis `verifierContacts()` |
| Minuterie 0,5 s | `deplacerLutins()` | chaque lutin avance, puis `verifierContacts()` |

Chacune commence par :

```cpp
if ( m_etat != EnCours )
    return;     // en pause ou partie finie : rien ne bouge
```

C'est **la seule ligne** qui gère à la fois la pause et la fin de partie pour le joueur,
les cadeaux et les lutins.

### `verifierContacts()` : la méthode la plus intéressante (à présenter à l'oral)

Elle est appelée après **n'importe quel** mouvement, donc un cadeau qui arrive sur un
Père Noël immobile est bien ramassé, et un lutin qui arrive sur lui le touche.

```cpp
void Partie::verifierContacts()
{
    QPoint ici = m_pereNoel.position();

    // 1) un lutin sur la même case ?
    for ( const Lutin & lutin : m_lutins )
        if ( lutin.position() == ici )
        {
            toucherParLutin();
            return;     // le Père Noël a changé de case : on s'arrête là
        }

    // 2) des cadeaux sur la même case ? (plusieurs possibles)
    for ( Cadeau & cadeau : m_cadeaux )
        if ( cadeau.estSurTerrain() && cadeau.position() == ici && ! m_pereNoel.hottePleine() )
        {
            cadeau.ramasser();
            m_pereNoel.mettreDansHotte();
        }

    // 3) sur le traîneau ? dépôt automatique
    if ( ici == m_traineau.position() )
        deposerHotte();
}
```

**Exemple d'appel d'une méthode depuis un autre objet** (demandé à l'oral) :
`Partie` appelle `m_pereNoel.mettreDansHotte()` et `cadeau.ramasser()` ;
`MainWindow` appelle `m_partie.deplacerCadeaux()`.

### Dépôt, victoire, contact

```cpp
void Partie::deposerHotte()
{
    m_traineau.deposer( m_pereNoel.viderHotte() );   // la hotte se vide dans le traîneau
    if ( m_traineau.nbCadeauxDeposes() == NB_CADEAUX )
        m_etat = Gagnee;                              // victoire seulement au dernier dépôt
}

void Partie::toucherParLutin()
{
    m_pereNoel.perdreVie();
    if ( m_pereNoel.nbVies() == 0 )
        m_etat = Perdue;
    else
    {
        m_pereNoel.placer( m_traineau.position() );   // retour au traîneau...
        deposerHotte();                               // ...avec dépôt des cadeaux transportés
    }
}
```

**La « protection »** dont parle le tableau de tests : après un contact, le Père Noël est
remis sur le traîneau, qui est **hors des parcours** des lutins (lutin horizontal ligne 3,
lutin vertical colonne 8). Il y est donc à l'abri jusqu'à ce qu'il reparte.

### `recommencer()`
Remet à zéro le traîneau, le Père Noël (sur le traîneau, 3 vies, hotte vide, 0 pas),
les 9 cadeaux (à leur case de départ, sur le terrain) et les 2 lutins, puis `m_etat = EnCours`.

---

## 7. La fenêtre : `MainWindow`

### Les minuteries (`QTimer`)
```cpp
connect(&m_timerCadeaux, SIGNAL(timeout()), this, SLOT(tempsCadeaux()));
connect(&m_timerLutins,  SIGNAL(timeout()), this, SLOT(tempsLutins()));
...
m_timerCadeaux.start(DELAI_CADEAUX_MS);   // timeout() toutes les 1000 ms
m_timerLutins.start(DELAI_LUTINS_MS);     // timeout() toutes les 500 ms
```
Le **signal** `timeout()` est relié au **slot** `tempsCadeaux()`, qui appelle
`m_partie.deplacerCadeaux()` puis `rafraichir()`.

Les minuteries tournent toujours ; c'est la `Partie` qui décide de ne rien faire si elle
est en pause ou finie. Ainsi une seule classe décide de l'état du jeu.

### Le clavier
`keyPressEvent` traduit chaque flèche en `(dx, dy)` et Espace en `basculerPause()`.
`grabKeyboard()` (du projet fourni) envoie toutes les touches à la fenêtre ; les boutons
et la vue sont en `NoFocus` pour qu'Espace ne « clique » pas un bouton par erreur.

### Les boutons
Qt relie automatiquement un slot nommé `on_<nomDuBouton>_clicked()` au clic :
`on_pushButtonPause_clicked()` et `on_pushButtonRecommencer_clicked()`.

### `rafraichir()`
1. Met à jour les 4 compteurs : `Hotte : 2/3`, `Déposés : 4/9`, `Vies : 3/3`, `Pas : 17`.
2. Vide la scène (`scene->clear()`) puis `m_partie.dessiner(scene)`.
3. Affiche un message, et un bandeau `PAUSE` / `GAGNÉ !` / `PERDU` sur le terrain.

![Pause](docs/capture_pause.png)

---

## 8. Les graphismes pixel-art

![Sprites](docs/sprites.png)

Images 16 × 16 pixels agrandies × 3 (48 × 48) sans lissage, comme un Sokoban, dans
`TPNoel/images/` : `pere_noel.png`, `cadeau.png`, `lutin.png`, `traineau.png`,
`neige.png` (sol), `chemin.png` (parcours des lutins).
Vous pouvez les remplacer par vos propres dessins (même nom, 48 × 48 conseillé).

**Ordre de dessin** (`Partie::dessiner`) : neige → chemins → traîneau → cadeaux → lutins → Père Noël.
Ce qui est dessiné en dernier passe au-dessus. Quand plusieurs cadeaux partagent une case,
un petit `x2`, `x3`… s'affiche.

---

## 9. Tests à faire (tableau du TP)

Faites chaque essai et notez **OK** ou le problème constaté.
(Ces règles ont aussi été vérifiées par un programme de test automatique pendant le développement : tout passait.)

| Essai | Comment faire | Résultat attendu | Bilan |
|---|---|---|---|
| Se déplacer dans les 4 directions et vers un bord | Au départ, appuyer ← et ↓ (bloqué), puis →, ↑… jusqu'au bord droit | Le personnage ne sort pas ; les pas n'augmentent pas contre un bord | |
| Attendre sans toucher au clavier | Observer 10 s | Cadeaux : 1 tentative/s ; lutins : 1 case/0,5 s, demi-tour au bout | |
| Ramasser 3 cadeaux puis un 4e | Aller sur 3 cadeaux, puis sur un 4e | Hotte 3/3 ; le 4e reste sur le terrain | |
| Revenir au traîneau avec 1 cadeau | Ramasser 1 cadeau, revenir en (0, 9) | Déposés +1, hotte 0/3 | |
| Ramasser le dernier cadeau puis le déposer | Jouer jusqu'au 9e | Pas de victoire avant le dépôt ; « GAGNÉ ! » après | |
| Contact, puis d'autres après la protection | Se placer sur le chemin d'un lutin | -1 vie, retour au traîneau avec dépôt ; à 0 vie : « PERDU » | |
| Pause puis reprise | Espace, attendre, Espace (ou le bouton) | Tout s'arrête, puis tout repart | |
| Recommencer après ramassages et contacts | Bouton *Recommencer* | 9 cadeaux, 3 vies, hotte vide, compteurs à 0, positions initiales | |

---

## 10. Croquis initial et modèle final : ce qui a changé

Croquis de départ : [classes](docs/croquis_classes.jpg) · [MainWindow](docs/croquis_mainwindow.jpg)

| Dans le croquis | Dans le code final | Pourquoi |
|---|---|---|
| `nb_vie` et `nb_cadeau` dans `MainWindow` **et** dans `PereNoel` | Uniquement dans `PereNoel` | Une donnée à un seul endroit : sinon les deux copies peuvent ne plus être d'accord. `MainWindow` les **demande** à la `Partie` pour les afficher. |
| `nb_vie`, `Pause()`, `etatNiveau()` dans une classe du milieu | Fusionné dans `Partie` (`m_etat`, `basculerPause()`, `etat()`) | Une seule classe gère les règles et l'état de la partie. |
| `Partie` presque vide, `Niveau()` | `Partie` contient tous les objets et les règles | C'est elle qui sait quand un contact a lieu (elle seule connaît tout le monde). |
| `inventaire()` dans `PereNoel` et `Traineau` | `mettreDansHotte()`, `viderHotte()`, `deposer()`, `nbCadeauxDeposes()` | Noms plus précis = plus faciles à expliquer. |
| `positionnerCadeau()` | `deplacerAuHasard()`, `ramasser()`, `reset()` | Le cadeau bouge seul, et doit pouvoir revenir au départ (Recommencer). |
| `Lutin` : `position`, `deplacement()` | + `m_debut`, `m_fin`, `m_direction`, `avancer()` | Pour faire demi-tour il faut connaître les extrémités et le sens. |
| Pas de nombre de pas | `m_nbPas` dans `PereNoel` | Exigé par l'affichage. |
| `Start()`, `Recommencer()`, `Pause()`, `Afficher...()` dans `MainWindow` | `demarrer()`, slots des boutons, `rafraichir()` qui affiche tout | Une seule méthode d'affichage, appelée après chaque événement. |
| — | 2 `QTimer` dans `MainWindow` | Pour les mouvements automatiques (1 s et 0,5 s). |

---

## 11. Pour aller plus loin

Le TP demande d'ajouter 1 ou 2 idées une fois le jeu de base terminé et testé. Quelques pistes :
- **Difficulté réglable** : vitesse des lutins (changer l'intervalle de `m_timerLutins`).
- **Bonus** : une case « cœur » qui redonne une vie.
- **Obstacles** : sapins infranchissables (une liste de cases interdites dans `Partie`).
- **Héritage** : une classe mère `ElementJeu` (position + `dessiner()`) pour les 4 objets.

---

## Organisation des fichiers

```
TPNoel/
├── TPNoel.pro           projet Qt
├── defines.h            constantes + APPLICATION_DIR
├── main.cpp             lance l'application (fourni)
├── mainwindow.h/.cpp/.ui la fenêtre
├── partie.h/.cpp        les règles
├── perenoel.h/.cpp      le joueur
├── cadeau.h/.cpp        un cadeau
├── lutin.h/.cpp         un lutin
├── traineau.h/.cpp      le traîneau
├── utilitaire.h/.cpp    outils (fourni, complété)
├── stylesheet.qss       couleurs de la fenêtre
└── images/              sprites pixel-art 48 × 48
docs/                    captures et croquis
```

La classe `Exemple` du projet fourni a été retirée (le TP autorise à la remplacer).

## Aide de l'IA (à noter pour le TP)

Le code a été généré avec l'aide d'une IA (Claude), puis compilé avec Qt 5.15 et
vérifié par des tests automatiques des règles. **À faire par le binôme** : relire chaque
classe, refaire les tests du §9 vous-mêmes, et noter au moins une vérification ou
correction que vous avez faite.
