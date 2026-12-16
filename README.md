# TP5 – La hotte du Père Noël (C++ / Qt 5)

Le Père Noël a perdu ses cadeaux. Il doit les ramasser (3 au maximum dans la hotte)
et les rapporter à son traîneau avant la fin du temps, en évitant les lutins
qui patrouillent. Le jeu compte **20 niveaux** : le niveau 1 correspond au
cahier des charges ; les suivants ajoutent des sapins, des lutins, des cadeaux et
des bonus (grande hotte, cookie).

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
5. [Les objets du jeu : `Traineau`, `Cadeau`, `Lutin`, `PereNoel`, `Bonus`](#5-les-objets-du-jeu)
6. [Les niveaux : la classe `Niveau`](#6-les-niveaux--la-classe-niveau)
7. [Les règles : la classe `Partie`](#7-les-règles--la-classe-partie)
8. [La fenêtre : `MainWindow` (clavier, minuteries, affichage graphique)](#8-la-fenêtre--mainwindow)
9. [Les graphismes pixel-art](#9-les-graphismes-pixel-art)
10. [Fonctionnalités ajoutées (« Pour aller plus loin »)](#10-fonctionnalités-ajoutées)
11. [Tests à faire](#11-tests-à-faire)
12. [Croquis initial et modèle final : ce qui a changé](#12-croquis-initial-et-modèle-final--ce-qui-a-changé)

---

## 0. Ouvrir et lancer le projet

1. Ouvrir `TPNoel/TPNoel.pro` dans Qt Creator, choisir le kit Qt 5, puis **Exécuter**.
   Après une mise à jour du projet : *Compiler > Exécuter qmake*, puis *Recompiler*.
2. **Si les images ne s'affichent pas** (carrés de couleur à la place), c'est le chemin
   `APPLICATION_DIR` dans `defines.h` qui ne correspond pas à votre dossier de build :

   | Où est le dossier de build ? | Valeur à mettre |
   |---|---|
   | À côté du projet : `build-TPNoel-Desktop...` (Qt 5, cas habituel) | `#define APPLICATION_DIR "../TPNoel/"` |
   | Dans le projet : `TPNoel/build/Desktop.../` (Qt 6) | `#define APPLICATION_DIR "../../"` |

   ⚠️ Le nom du dossier doit correspondre : le projet s'appelle `TPNoel` (sans tréma).
   Le jeu reste jouable même si les images ne sont pas trouvées (carrés de couleur),
   et un message dans la console indique le chemin essayé.

**Commandes** : flèches = se déplacer, Espace (ou bouton) = pause / reprise /
niveau suivant, bouton *Recommencer* = nouvelle partie au niveau 1.

Le code fonctionne avec toutes les versions de Qt 5 (pas de `QRandomGenerator`, qui
n'existe qu'à partir de Qt 5.10).

---

## 1. Lire le cahier des charges

Avant d'écrire du code, on transforme le tableau du TP en règles précises :

| Règle | Traduction dans le code |
|---|---|
| Grille 15 × 10, départ sur le traîneau en bas à gauche | `NB_COLONNES = 15`, `NB_LIGNES = 10`, traîneau en `(0, 9)` |
| Flèches = 1 case, sans sortir | `Partie::deplacerPereNoel()` refuse une case hors grille (ou un sapin) |
| Chaque seconde, les cadeaux tentent 1 pas au hasard (pas dehors, pas sur le traîneau) | `QTimer` 1000 ms → `Partie::deplacerCadeaux()` |
| Ramassage au contact, même si le Père Noël est immobile ; hotte max 3 | `Partie::verifierContacts()` appelée après **chaque** mouvement |
| Traîneau = dépôt automatique de la hotte | `Partie::deposerHotte()` |
| 2 lutins, 1 case toutes les 0,5 s, demi-tour au bout | `QTimer` 500 ms → `Lutin::avancer()` |
| Contact lutin = -1 vie, retour au traîneau + dépôt | `Partie::toucherParLutin()` (⚠️ règle modifiée à votre demande, voir §7 et §10) |
| Afficher hotte /3, déposés /9, vies /3, pas | Barre d'icônes (coeurs, cadeaux) + texte pour les pas |
| Victoire à 9 déposés, défaite à 0 vie, tout s'arrête | `m_etat` ; plus rien ne bouge si l'état n'est pas `EnCours` |
| Pause / reprise | `Partie::basculerPause()` |
| Recommencer | `Partie::recommencer()` |

---

## 2. Du croquis aux classes

On garde l'idée du croquis : **un objet du jeu = une classe**, et une classe `Partie`
qui les rassemble. `MainWindow` ne fait que l'affichage et la réception des événements.

| Classe | Responsabilité (ce qu'elle sait / fait) | Attributs |
|---|---|---|
| `PereNoel` | Le joueur : il bouge, remplit/vide sa hotte, perd ou gagne des vies, compte ses pas | `m_position`, `m_nbCadeauxHotte`, `m_capaciteHotte`, `m_nbVies`, `m_nbPas` |
| `Cadeau` | Choisit un pas au hasard ; sait s'il est sur le terrain, dans la hotte ou dans le traîneau | `m_position`, `m_etat` |
| `Lutin` | Patrouille entre 2 cases et fait demi-tour | `m_debut`, `m_fin`, `m_position`, `m_direction` |
| `Traineau` | Lieu de départ et de dépôt, compte les cadeaux déposés | `m_position`, `m_nbCadeauxDeposes` |
| `Bonus` | Un bonus posé sur la grille : grande hotte ou cookie | `m_position`, `m_type`, `m_present` |
| `Niveau` | La **description** d'un niveau : carte (sapins, cadeaux, bonus), lutins, durée | `m_numero`, `m_dureeSecondes`, `m_obstacles`, `m_departsCadeaux`, `m_parcoursLutins`, `m_positionsGrandesHottes`, `m_positionsCookies` |
| `Partie` | **Les règles** : crée les objets du niveau, vérifie les contacts, gère le chronomètre et l'état | `m_niveau`, `m_pereNoel`, `m_traineau`, `m_bonus`, `m_cadeaux`, `m_lutins`, `m_tempsRestant`, `m_etat` |
| `MainWindow` | La fenêtre : clavier, boutons, 3 minuteries, affichage | `m_ui`, `m_partie`, `m_timerCadeaux`, `m_timerLutins`, `m_timerChrono` |
| `Utilitaire` | Outils communs (fourni, complété) : chemins, test « case dans la grille », dessin | — (méthodes `static`) |

### Diagramme de classes

![Diagramme de classes](docs/diagramme_classes.jpg)

Image : [`docs/diagramme_classes.jpg`](docs/diagramme_classes.jpg) · fichier source PlantUML : [`docs/diagramme_classes.puml`](docs/diagramme_classes.puml)
(pour le modifier : coller le texte sur plantuml.com, ou `java -jar plantuml.jar diagramme_classes.puml`).

Version **compacte pour le diaporama** (accesseurs regroupés, signatures courtes) : [`docs/diagramme_classes_compact.jpg`](docs/diagramme_classes_compact.jpg) · source : [`docs/diagramme_classes_compact.puml`](docs/diagramme_classes_compact.puml).

Version simplifiée (affichée directement par GitHub) :

```mermaid
classDiagram
    direction LR
    class MainWindow {
        -Ui::MainWindow* m_ui
        -Partie m_partie
        -QTimer m_timerCadeaux
        -QTimer m_timerLutins
        -QTimer m_timerChrono
        +demarrer()
        #keyPressEvent(event)
        -tempsCadeaux()
        -tempsLutins()
        -tempsChrono()
        -actionPause()
        -rafraichir()
        -dessinerInfos()
    }
    class Partie {
        -Niveau m_niveau
        -PereNoel m_pereNoel
        -Traineau m_traineau
        -QVector~Bonus~ m_bonus
        -QVector~Cadeau~ m_cadeaux
        -QVector~Lutin~ m_lutins
        -int m_tempsRestant
        -Etat m_etat
        +recommencer()
        +passerNiveauSuivant()
        +basculerPause()
        +deplacerPereNoel(dx, dy)
        +deplacerCadeaux()
        +deplacerLutins()
        +decompterSeconde()
        +dessiner(scene)
        -chargerNiveau(numero)
        -estCaseLibre(caseGrille) bool
        -verifierContacts()
        -ramasserBonus(bonus)
        -deposerHotte()
        -toucherParLutin()
    }
    class Niveau {
        -int m_numero
        -int m_dureeSecondes
        -QVector~QPoint~ m_obstacles
        -QVector~QPoint~ m_departsCadeaux
        -QVector~QLine~ m_parcoursLutins
        -QVector~QPoint~ m_positionsGrandesHottes
        -QVector~QPoint~ m_positionsCookies
        +estObstacle(caseGrille) bool
        -lireCarte(carte)
    }
    class PereNoel {
        -QPoint m_position
        -int m_nbCadeauxHotte
        -int m_capaciteHotte
        -int m_nbVies
        -int m_nbPas
        +reset(depart)
        +preparerNiveau(depart)
        +deplacer(dx, dy) bool
        +placer(caseGrille)
        +hottePleine() bool
        +mettreDansHotte()
        +agrandirHotte(capacite)
        +viderHotte() int
        +perdreVie()
        +gagnerVie()
    }
    class Cadeau {
        -QPoint m_position
        -Etat m_etat
        +destinationAuHasard() QPoint
        +allerA(caseGrille)
        +ramasser()
        +deposer()
        +retomber(caseGrille)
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
    }
    class Bonus {
        -QPoint m_position
        -Type m_type
        -bool m_present
        +ramasser()
        +type() Type
        +estPresent() bool
    }
    MainWindow *-- "1" Partie
    Partie *-- "1" Niveau : niveau en cours
    Partie *-- "1" PereNoel
    Partie *-- "1" Traineau
    Partie *-- "0..*" Bonus
    Partie *-- "9..14" Cadeau
    Partie *-- "2..6" Lutin
```

Toutes les relations sont des **compositions** (losange plein) : la `Partie` crée et
possède ses objets, qui disparaissent avec elle. Ce sont des attributs « par valeur »
(pas de pointeurs, donc pas de `new` / `delete` à gérer).
Les multiplicités dépendent du niveau : 9 à 14 cadeaux, 2 à 6 lutins, 0 à 2 bonus.

> **Pourquoi pas d'héritage pour les bonus ?** La grande hotte et le cookie ne diffèrent
> que par leur image et leur effet. Un attribut `m_type` (une `enum`) suffit ; une classe
> mère `Bonus` avec deux classes filles serait plus lourde pour un seul `if`.

> **Pourquoi pas de classe `Sapin` ?** Un sapin ne bouge pas et n'a aucun comportement :
> une simple liste de cases (`QVector<QPoint> m_obstacles` dans `Niveau`) suffit.

---

## 3. Les constantes (`defines.h`)

Tous les nombres du cahier des charges sont regroupés au même endroit :

```cpp
const int NB_COLONNES = 15;
const int NB_LIGNES = 10;
const int TAILLE_CASE = 48;           // pixels
const int NB_CADEAUX = 9;             // niveau 1 (les autres niveaux en ont plus)
const int CAPACITE_HOTTE = 3;
const int CAPACITE_HOTTE_BONUS = 5;   // avec le bonus grande hotte
const int NB_NIVEAUX = 20;
const int NB_VIES = 3;
const bool HOTTE_PERDUE_AU_CONTACT = true;   // voir §7
const int DELAI_CADEAUX_MS = 1000;    // 1 s
const int DELAI_LUTINS_MS = 500;      // 0,5 s
const int DELAI_CHRONO_MS = 1000;     // 1 s
```

Avantage : pour changer une règle (ex. hotte de 4), on ne modifie qu'une ligne.

**Coordonnées** : une position est un `QPoint` où `x` = colonne (0 à 14) et `y` = ligne
(0 à 9). La ligne 0 est en haut. Le traîneau est donc en `(0, 9)`.

---

## 4. L'outil de dessin (`Utilitaire`)

La classe fournie par le prof a été complétée par des méthodes `static` (appelables sans objet) :

- `estDansGrille(caseGrille)` : `true` si 0 ≤ x < 15 et 0 ≤ y < 10.
- `dessinerCase(scene, "cadeau.png", position)` : pose l'image sur la case.
  Passage case → pixels : `x * TAILLE_CASE`, `y * TAILLE_CASE`.
- `dessinerIcone(scene, "coeur.png", x, y, taille, allumee)` : petite icône de la barre
  d'informations ; si `allumee` vaut `false`, l'icône est pâle (`setOpacity(0.25)`).
- `image(nom)` (privée) : charge l'image **une seule fois** (gardée dans une `static QMap`),
  car on redessine plusieurs fois par seconde. Si le fichier manque, renvoie un carré coloré.

Chaque objet se dessine lui-même, comme `Exemple::dessinerExemple()` du projet fourni :

```cpp
void Cadeau::dessiner( QGraphicsScene * scene ) const
{
    if ( m_etat == SurTerrain )
        Utilitaire::dessinerCase( scene, "cadeau.png", m_position );
}
```

---

## 5. Les objets du jeu

### `Traineau` (le plus simple)
- Position fixe `(0, NB_LIGNES - 1)` donnée dans le constructeur.
- `deposer(n)` ajoute `n` au compteur `m_nbCadeauxDeposes`. `reset()` le remet à 0.

### `Cadeau` : 3 états et « le cadeau choisit, la partie vérifie »
- Un cadeau est dans l'un de ces 3 états :
  ```cpp
  enum Etat { SurTerrain, DansHotte, DansTraineau };
  ```
  `ramasser()` → `DansHotte` ; `deposer()` → `DansTraineau` ; `retomber(case)` → `SurTerrain`.
  Il faut savoir **lesquels** sont dans la hotte pour les faire retomber quand le Père
  Noël est touché (§7). Seuls les cadeaux `SurTerrain` sont dessinés et bougent.
- `destinationAuHasard()` tire une direction et renvoie la case voisine, **sans bouger** :
  ```cpp
  const QPoint directions[4] = { QPoint(1,0), QPoint(-1,0), QPoint(0,1), QPoint(0,-1) };
  int tirage = std::rand() % 4;   // reste de la division par 4 : 0, 1, 2 ou 3
  return m_position + directions[tirage];
  ```
  C'est la `Partie` qui sait où sont les bords, les sapins et le traîneau : elle vérifie
  la case, puis appelle `allerA(destination)` si elle est autorisée (voir §7).
- `std::srand(std::time(nullptr))` dans `main.cpp` change le hasard à chaque lancement.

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
- `deplacer(dx, dy)` : avance d'une case et compte un pas.
- La hotte : `hottePleine()` compare à `m_capaciteHotte` (3, ou 5 avec le bonus),
  `mettreDansHotte()`, `agrandirHotte(5)`, `viderHotte()` (renvoie le nombre vidé).
- Les vies : `perdreVie()` (pas en dessous de 0), `gagnerVie()` (pas au-dessus de 3).
- `reset(depart)` : nouvelle partie (3 vies, 0 pas, hotte vide de 3).
  `preparerNiveau(depart)` : nouveau niveau (hotte vide de 3, **vies et pas gardés**).

### `Bonus` : grande hotte ou cookie
```cpp
enum Type { GrandeHotte, Cookie };
```
- `ramasser()` le fait disparaître (`m_present = false`).
- `dessiner()` choisit l'image selon le type : `bonus_hotte.png` ou `cookie.png`.
- L'**effet** du bonus est appliqué par la `Partie` (§7), car il touche le Père Noël.

---

## 6. Les niveaux : la classe `Niveau`

Un niveau est **une description** (il ne bouge pas). Il est écrit sous forme de carte
de 10 lignes de 15 caractères, très facile à lire et à modifier :

```cpp
case 2:
    // Niveau 2 : 10 cadeaux, 3 lutins, des sapins, une grande hotte et un cookie.
    m_dureeSecondes = 150;
    lireCarte( QStringList()
        << "..S..........C."
        << ".C.S......S...."
        << ".....C....S.C.."
        << "..............."
        << "...SS.C....SS.."
        << ".C....K.....C.."
        << "..............."
        << "..S..C...S...H."
        << "....S.....C..S."
        << "......C........" );
    m_parcoursLutins
        << QLine( 1, 3, 13, 3 )
        << QLine( 8, 0, 8, 9 )
        << QLine( 12, 6, 2, 6 );
    break;
```

| Symbole | Signification |
|---|---|
| `.` | neige |
| `S` | sapin (obstacle) |
| `C` | cadeau |
| `H` | bonus « grande hotte » |
| `K` | cookie (redonne une vie) |

`lireCarte()` parcourt la carte avec deux boucles (lignes, colonnes) et remplit
`m_obstacles`, `m_departsCadeaux`, `m_positionsGrandesHottes` et `m_positionsCookies`.
Les lutins sont donnés à part, avec un `QLine` (segment début → fin), car un parcours
n'est pas une seule case. Le constructeur choisit le niveau avec un `switch ( m_numero )`.

### Les 20 niveaux

| Niveaux | Cadeaux | Lutins | Sapins | Bonus | Temps |
|---|---|---|---|---|---|
| 1 (= cahier des charges) | 9 | 2 | 0 | aucun | 180 s |
| 2 | 10 | 3 | 12 | hotte + cookie | 150 s |
| 3 | 12 | 4 | 15 | hotte + cookie | 180 s |
| 4 à 6 | 10 | 3 | 12 à 14 | hotte + cookie | 170 s |
| 7 à 10 | 11 à 12 | 4 | 15 à 18 | hotte + cookie | 170 à 190 s |
| 11 à 14 | 12 à 13 | 5 | 19 à 22 | hotte + cookie | 180 à 190 s |
| 15 à 20 | 13 à 14 | 6 | 23 à 28 | hotte + cookie | 190 à 200 s |

Les niveaux 1 à 3 ont été écrits à la main. Les niveaux 4 à 20 ont été **tirés au
hasard** par un petit programme Python (`outils/generer_niveaux.py`), qui n'accepte une
carte que si elle respecte les règles, puis les a recopiés dans `niveau.cpp`.
Dans le jeu, ce sont des cartes fixes, comme les 3 premières.

**Règles d'une carte valide** (vérifiées pour les 20 niveaux) :
- pas de sapin sur le parcours d'un lutin, ni sur le traîneau `(0, 9)` ;
- aucun lutin ne passe sur le traîneau ;
- toutes les cases libres sont atteignables depuis le traîneau (pas de zone fermée par des sapins).

Pour modifier un niveau, changez simplement ses lignes dans `niveau.cpp` en respectant ces règles.

![Niveau 20](docs/capture_niveau20.png)

---

## 7. Les règles : la classe `Partie`

C'est **le cœur du jeu**. Elle possède tous les objets du niveau en cours et un état :

```cpp
enum Etat { EnCours, EnPause, NiveauReussi, Gagnee, Perdue };
```

### Charger un niveau
`chargerNiveau(numero)` crée les objets à partir de la description :

```cpp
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
```

- `recommencer()` = `m_pereNoel.reset(...)` (3 vies, 0 pas) + `chargerNiveau(1)`.
- `passerNiveauSuivant()` = `chargerNiveau(numero + 1)`, seulement si l'état est `NiveauReussi`.

### Les 4 « déclencheurs »

| Qui appelle ? | Méthode | Ce qu'elle fait |
|---|---|---|
| Flèche du clavier | `deplacerPereNoel(dx, dy)` | si la case est libre : déplace le joueur puis `verifierContacts()` |
| Minuterie 1 s | `deplacerCadeaux()` | chaque cadeau tente un pas, puis `verifierContacts()` |
| Minuterie 0,5 s | `deplacerLutins()` | chaque lutin avance, puis `verifierContacts()` |
| Minuterie 1 s | `decompterSeconde()` | le temps diminue ; à 0 → `Perdue` |

Chacune commence par :

```cpp
if ( m_etat != EnCours )
    return;     // en pause ou niveau fini : rien ne bouge
```

C'est **la seule ligne** qui gère à la fois la pause et la fin de partie pour le joueur,
les cadeaux, les lutins **et le chronomètre**.

### Cases libres : bords et sapins

```cpp
bool Partie::estCaseLibre( const QPoint & caseGrille ) const
{
    return Utilitaire::estDansGrille( caseGrille ) && ! m_niveau.estObstacle( caseGrille );
}
```

Utilisée pour le Père Noël, et pour les cadeaux (avec en plus l'interdiction du traîneau) :

```cpp
QPoint destination = cadeau.destinationAuHasard();
if ( estCaseLibre(destination) && destination != m_traineau.position() )
    cadeau.allerA( destination );
```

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

    // 2) un bonus ? (avant les cadeaux, pour profiter tout de suite de la grande hotte)
    for ( Bonus & bonus : m_bonus )
        if ( bonus.estPresent() && bonus.position() == ici )
            ramasserBonus( bonus );

    // 3) des cadeaux sur la même case ? (plusieurs possibles)
    for ( Cadeau & cadeau : m_cadeaux )
        if ( cadeau.estSurTerrain() && cadeau.position() == ici && ! m_pereNoel.hottePleine() )
        {
            cadeau.ramasser();
            m_pereNoel.mettreDansHotte();
        }

    // 4) sur le traîneau ? dépôt automatique
    if ( ici == m_traineau.position() )
        deposerHotte();
}
```

**Exemple d'appel d'une méthode depuis un autre objet** (demandé à l'oral) :
`Partie` appelle `m_pereNoel.mettreDansHotte()` et `cadeau.ramasser()` ;
`MainWindow` appelle `m_partie.deplacerCadeaux()`.

### Les bonus : `ramasserBonus()`

```cpp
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
```

Le cookie n'est mangé **que s'il manque une vie**. Sinon il ne se passe rien et il reste
sur la grille : on peut revenir le chercher plus tard (même logique qu'un cadeau quand la
hotte est pleine).

### Dépôt et fin de niveau

```cpp
void Partie::deposerHotte()
{
    m_traineau.deposer( m_pereNoel.viderHotte() );   // la hotte se vide dans le traîneau

    for ( Cadeau & cadeau : m_cadeaux )
        if ( cadeau.etat() == Cadeau::DansHotte )
            cadeau.deposer();                         // ces cadeaux sont maintenant au traîneau

    if ( m_traineau.nbCadeauxDeposes() == nbCadeauxMission() )
    {
        if ( m_niveau.numero() < NB_NIVEAUX )
            m_etat = NiveauReussi;      // on attend que le joueur passe au suivant
        else
            m_etat = Gagnee;            // 20e niveau réussi : victoire
    }
}
```

### Contact avec un lutin : les cadeaux de la hotte retombent

```cpp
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
            if ( cadeau.etat() == Cadeau::DansHotte )
                cadeau.retomber( lieuDuContact );   // ...ses cadeaux retombent sur la grille
        m_pereNoel.placer( m_traineau.position() );
    }
    else
    {
        m_pereNoel.placer( m_traineau.position() );
        deposerHotte();                             // règle du cahier des charges
    }
}
```

- Les cadeaux **de la hotte** retombent sur la case où le Père Noël a été touché, puis
  repartent au hasard. Ceux **déjà dans le traîneau** sont gardés.
- ⚠️ Le cahier des charges du TP dit l'inverse (« retour au traîneau **avec dépôt** des
  cadeaux transportés »). Pour la démonstration au prof, mettez
  `HOTTE_PERDUE_AU_CONTACT = false` dans `defines.h` : on retrouve la règle du TP.

**La « protection »** dont parle le tableau de tests : après un contact, le Père Noël est
remis sur le traîneau, qui est **hors des parcours** de tous les lutins. Il y est donc à
l'abri jusqu'à ce qu'il reparte.

---

## 8. La fenêtre : `MainWindow`

### Les 3 minuteries (`QTimer`)
```cpp
connect(&m_timerCadeaux, SIGNAL(timeout()), this, SLOT(tempsCadeaux()));
connect(&m_timerLutins,  SIGNAL(timeout()), this, SLOT(tempsLutins()));
connect(&m_timerChrono,  SIGNAL(timeout()), this, SLOT(tempsChrono()));
...
m_timerCadeaux.start(DELAI_CADEAUX_MS);   // timeout() toutes les 1000 ms
m_timerLutins.start(DELAI_LUTINS_MS);     // timeout() toutes les 500 ms
m_timerChrono.start(DELAI_CHRONO_MS);     // timeout() toutes les 1000 ms
```
Le **signal** `timeout()` est relié au **slot** `tempsChrono()`, qui appelle
`m_partie.decompterSeconde()` puis `rafraichir()`.

Les minuteries tournent toujours ; c'est la `Partie` qui décide de ne rien faire si elle
est en pause ou finie. Ainsi une seule classe décide de l'état du jeu.

> Pourquoi un 3e timer pour le chrono, alors que celui des cadeaux tourne aussi chaque
> seconde ? Parce que ce sont deux règles différentes : si on change la vitesse des
> cadeaux, le temps doit rester en secondes.

### Le clavier et les boutons
- `keyPressEvent` traduit chaque flèche en `(dx, dy)`, et Espace appelle `actionPause()`.
- `actionPause()` : si le niveau est réussi → `passerNiveauSuivant()`, sinon `basculerPause()`.
  Le même bouton affiche donc *Pause*, *Reprendre* ou *Niveau suivant*.
- Qt relie automatiquement un slot nommé `on_<nomDuBouton>_clicked()` au clic.
- `grabKeyboard()` (du projet fourni) envoie toutes les touches à la fenêtre ; les boutons
  et les vues sont en `NoFocus` pour qu'Espace ne « clique » pas un bouton par erreur.

### L'affichage graphique des vies et des cadeaux : `dessinerInfos()`
Une deuxième `QGraphicsView` (`graphicsViewInfos`) au-dessus du terrain affiche des icônes :

| Zone | Icônes | Pâle = |
|---|---|---|
| **Vies** | 3 coeurs | vie perdue |
| **Hotte** | 3 places (5 avec le bonus) | place vide |
| **Traîneau** | 1 cadeau par cadeau de la mission (9 à 14) | pas encore déposé |

```cpp
for ( int i = 0; i < NB_VIES; i++ )
    Utilitaire::dessinerIcone(scene, "coeur.png", 10 + i * ecart, yIcones, taille,
                              i < m_partie.nbVies());      // allumé si i < nombre de vies
```

Pour la zone « Traîneau », l'écart entre icônes est calculé pour que 14 cadeaux tiennent
dans la largeur. Le niveau, le temps restant et les pas restent en texte au-dessus.

### `rafraichir()`
1. Met à jour les textes (niveau, temps, pas) et redessine la barre d'icônes.
2. Vide la scène du terrain puis `m_partie.dessiner(scene)`.
3. Affiche un message, et un bandeau `PAUSE` / `NIVEAU 1 RÉUSSI` / `GAGNÉ !` / `PERDU`
   (avec la raison : « Plus de vies » ou « Temps écoulé »).

![Niveau réussi](docs/capture_reussi.png)

---

## 9. Les graphismes pixel-art

![Sprites](docs/sprites.png)

Images 16 × 16 pixels agrandies × 3 (48 × 48) sans lissage, comme un Sokoban, dans
`TPNoel/images/` : `pere_noel.png`, `cadeau.png`, `lutin.png`, `traineau.png`,
`neige.png` (sol), `chemin.png` (parcours des lutins), `sapin.png`, `bonus_hotte.png`,
`coeur.png`, `cookie.png`.
Vous pouvez les remplacer par vos propres dessins (même nom, 48 × 48 conseillé).

**Ordre de dessin** (`Partie::dessiner`) : neige → chemins → sapins → traîneau → bonus →
cadeaux → lutins → Père Noël. Ce qui est dessiné en dernier passe au-dessus.
Quand plusieurs cadeaux partagent une case, un petit `x2`, `x3`… s'affiche.

---

## 10. Fonctionnalités ajoutées

Le TP demande de **préciser les règles, leur intégration au modèle et leur test**.

| Fonctionnalité | Règle | Intégration au modèle | Test |
|---|---|---|---|
| **Chronomètre de mission** | Chaque niveau donne un temps pour rapporter tous ses cadeaux. À 0 : défaite « Temps écoulé ». Le temps s'arrête en pause. | `Partie::m_tempsRestant`, `decompterSeconde()` appelée par un 3e `QTimer` de `MainWindow` | Attendre la fin du temps → « PERDU / Temps écoulé » ; pause → le temps ne bouge plus |
| **20 niveaux** | Mission réussie → écran « NIVEAU x RÉUSSI », Espace pour continuer. Les vies et les pas sont gardés ; la hotte, le traîneau, les bonus et le temps repartent à zéro. Le 20e niveau réussi = victoire. *Recommencer* repart au niveau 1. | Classe `Niveau` (cartes texte, `switch`) ; `Partie::chargerNiveau()`, `passerNiveauSuivant()`, état `NiveauReussi` | Réussir le niveau 1 → bandeau, Espace → niveau 2 avec les mêmes vies |
| **Obstacles (sapins)** | Ni le Père Noël ni les cadeaux ne peuvent aller sur un sapin. | `Niveau::m_obstacles`, `Partie::estCaseLibre()` | Foncer dans un sapin : on ne bouge pas, le nombre de pas n'augmente pas |
| **Plus de lutins** | 2 au niveau 1, jusqu'à 6 au niveau 15 et plus. | Liste `m_parcoursLutins` (`QLine`) dans `Niveau` | Compter les lutins à chaque niveau |
| **Bonus grande hotte** | Un sac sur la grille (niveaux 2 à 20). Le ramasser porte la hotte à 5 places jusqu'à la fin du niveau. | `Bonus` de type `GrandeHotte` ; `PereNoel::m_capaciteHotte`, `agrandirHotte()` | Prendre le sac → 5 places dans la barre « Hotte » ; ramasser 5 cadeaux |
| **Bonus cookie** | Un cookie sur la grille (niveaux 2 à 20). S'il manque une vie : +1 vie et il disparaît. Sinon : rien, il reste sur la grille. | `Bonus` de type `Cookie` ; `Partie::ramasserBonus()`, `PereNoel::gagnerVie()` | Avec 3 vies : le cookie reste ; avec 2 vies : un coeur se rallume, le cookie disparaît |
| **Hotte perdue au contact** | Touché par un lutin : les cadeaux de la hotte retombent là où il a été touché ; ceux du traîneau sont gardés. | `Cadeau::m_etat` (`SurTerrain`, `DansHotte`, `DansTraineau`), `Cadeau::retomber()`, `HOTTE_PERDUE_AU_CONTACT` | Ramasser 2 cadeaux, se faire toucher → hotte vide, 2 cadeaux sur la grille, compteur du traîneau inchangé |
| **Affichage graphique** | Vies, hotte et cadeaux déposés en icônes. | `MainWindow::dessinerInfos()`, `Utilitaire::dessinerIcone()` | Perdre une vie → un coeur pâlit |

> Le **niveau 1 garde la grille du cahier des charges** (9 cadeaux, 2 lutins, pas de
> sapin, pas de bonus) : les tests du TP se font sur ce niveau. Seule différence :
> la hotte perdue au contact. Mettez `HOTTE_PERDUE_AU_CONTACT = false` pour le test
> « retour et dépôt s'il reste une vie ».

![Niveau 2 après un contact](docs/capture_niveau2.png)

*Niveau 2 juste après un contact : les 2 cadeaux de la hotte sont retombés sous le lutin
de gauche (ligne 3), le cadeau déjà déposé reste allumé dans « Traîneau ». On voit aussi le cookie.*

---

## 11. Tests à faire

Faites chaque essai et notez **OK** ou le problème constaté.
(Ces règles ont aussi été vérifiées par un programme de test automatique pendant le développement : tout passait.)

### Tableau du TP (au niveau 1)

| Essai | Comment faire | Résultat attendu | Bilan |
|---|---|---|---|
| Se déplacer dans les 4 directions et vers un bord | Au départ, appuyer ← et ↓ (bloqué), puis →, ↑… jusqu'au bord droit | Le personnage ne sort pas ; les pas n'augmentent pas contre un bord | |
| Attendre sans toucher au clavier | Observer 10 s | Cadeaux : 1 tentative/s ; lutins : 1 case/0,5 s, demi-tour au bout | |
| Ramasser 3 cadeaux puis un 4e | Aller sur 3 cadeaux, puis sur un 4e | Hotte : 3 icônes allumées ; le 4e reste sur le terrain | |
| Revenir au traîneau avec 1 cadeau | Ramasser 1 cadeau, revenir en (0, 9) | 1 cadeau de plus allumé dans « Traîneau », hotte vide | |
| Ramasser le dernier cadeau puis le déposer | Jouer jusqu'au 9e | Pas de fin avant le dépôt ; « NIVEAU 1 RÉUSSI » après | |
| Contact, puis d'autres après la protection | Se placer sur le chemin d'un lutin, avec des cadeaux dans la hotte | Un coeur pâlit, retour au traîneau ; avec `HOTTE_PERDUE_AU_CONTACT = false` : dépôt ; avec `true` : les cadeaux retombent ; à 0 vie : « PERDU » | |
| Pause puis reprise | Espace, attendre, Espace (ou le bouton) | Tout s'arrête (temps compris), puis tout repart | |
| Recommencer après ramassages et contacts | Bouton *Recommencer* | Niveau 1, 9 cadeaux, 3 coeurs, hotte vide, compteurs à 0, temps 180 s | |

### Fonctionnalités ajoutées

| Essai | Résultat attendu | Bilan |
|---|---|---|
| Laisser le temps arriver à 0 | « PERDU – Temps écoulé », plus rien ne bouge | |
| Espace après « NIVEAU 1 RÉUSSI » | Niveau 2 : 10 cadeaux, 3 lutins, sapins ; vies et pas conservés | |
| Aller contre un sapin | Pas de déplacement, pas de pas compté | |
| Observer un cadeau à côté d'un sapin | Il ne va jamais sur le sapin | |
| Prendre le sac (niveau 2) | Il disparaît ; la hotte passe à 5 places | |
| Aller sur le cookie avec 3 vies | Rien ne se passe, le cookie reste | |
| Aller sur le cookie avec 2 vies | Un coeur se rallume, le cookie disparaît | |
| Se faire toucher avec 2 cadeaux dans la hotte (et 1 au traîneau) | Hotte vide, 2 cadeaux réapparaissent sur la grille, le traîneau garde son cadeau | |
| Réussir le niveau 20 | « GAGNÉ ! » | |

---

## 12. Croquis initial et modèle final : ce qui a changé

Croquis de départ : [classes](docs/croquis_classes.jpg) · [MainWindow](docs/croquis_mainwindow.jpg)

| Dans le croquis | Dans le code final | Pourquoi |
|---|---|---|
| `nb_vie` et `nb_cadeau` dans `MainWindow` **et** dans `PereNoel` | Uniquement dans `PereNoel` | Une donnée à un seul endroit : sinon les deux copies peuvent ne plus être d'accord. `MainWindow` les **demande** à la `Partie` pour les afficher. |
| `nb_vie`, `Pause()`, `etatNiveau()` dans une classe du milieu | Fusionné dans `Partie` (`m_etat`, `basculerPause()`, `etat()`) | Une seule classe gère les règles et l'état de la partie. |
| `Partie` presque vide, `Niveau()` | `Partie` contient tous les objets et les règles ; une classe `Niveau` décrit chaque niveau | La `Partie` seule connaît tout le monde, donc elle seule sait quand un contact a lieu. Le `Niveau` ne contient que des données. |
| `inventaire()` dans `PereNoel` et `Traineau` | `mettreDansHotte()`, `viderHotte()`, `deposer()`, `nbCadeauxDeposes()` | Noms plus précis = plus faciles à expliquer. |
| `positionnerCadeau()` | `destinationAuHasard()`, `allerA()`, `ramasser()`, `deposer()`, `retomber()` | Le cadeau choisit, la partie vérifie (elle connaît les sapins et le traîneau). Le cadeau connaît son état pour pouvoir retomber. |
| `Lutin` : `position`, `deplacement()` | + `m_debut`, `m_fin`, `m_direction`, `avancer()` | Pour faire demi-tour il faut connaître les extrémités et le sens. |
| Pas de nombre de pas | `m_nbPas` dans `PereNoel` | Exigé par l'affichage. |
| `Start()`, `Recommencer()`, `Pause()`, `Afficher...()` dans `MainWindow` | `demarrer()`, slots des boutons, `rafraichir()` + `dessinerInfos()` | Une seule méthode d'affichage, appelée après chaque événement. |
| — | 3 `QTimer` dans `MainWindow` | Pour les mouvements automatiques (1 s, 0,5 s) et le chronomètre. |

---

## Organisation des fichiers

```
TPNoel/
├── TPNoel.pro            projet Qt
├── defines.h             constantes + APPLICATION_DIR
├── main.cpp              lance l'application (fourni)
├── mainwindow.h/.cpp/.ui la fenêtre
├── partie.h/.cpp         les règles
├── niveau.h/.cpp         les 20 niveaux (cartes)
├── perenoel.h/.cpp       le joueur
├── cadeau.h/.cpp         un cadeau
├── lutin.h/.cpp          un lutin
├── traineau.h/.cpp       le traîneau
├── bonus.h/.cpp          un bonus (grande hotte ou cookie)
├── utilitaire.h/.cpp     outils (fourni, complété)
├── stylesheet.qss        couleurs de la fenêtre
└── images/               sprites pixel-art 48 × 48
outils/                   programme qui a généré les niveaux 4 à 20 (pas utilisé par le jeu)
docs/                     captures et croquis
```

La classe `Exemple` du projet fourni a été retirée (le TP autorise à la remplacer).

Pour régénérer `niveau.cpp` avec d'autres cartes (facultatif, Python 3 nécessaire) :
`python3 outils/generer_niveaux.py outils/niveau_modele.cpp TPNoel/niveau.cpp`
(changez la graine `random.Random(2026)` pour obtenir d'autres niveaux 4 à 20).

## Aide de l'IA (à noter pour le TP)

Le code a été généré avec l'aide d'une IA (Claude), puis compilé avec Qt 5.15 et
vérifié par des tests automatiques des règles. Une correction a déjà été faite après un
essai en salle : `QRandomGenerator` n'existait pas dans la version de Qt utilisée, il a
été remplacé par `std::rand()`. **À faire par le binôme** : relire chaque classe, refaire
les tests du §11 vous-mêmes, et noter au moins une vérification ou correction que vous
avez faite.
