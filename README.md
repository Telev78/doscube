# DosCube

**DosCube** est un Rubik's Cube 3×3×3 en 3D pour MS-DOS, écrit en C++ avec Borland C++ 3.1. Le cube s'affiche en VGA 320×200 en 256 couleurs, en 640×350 en 16 couleurs (VGA et EGA) ou en 320×200 en 16 couleurs (EGA), et se manipule entièrement à la souris : on l'oriente dans l'espace, on tourne les tranches en faisant glisser le pointeur, on le mélange, puis on essaie de le résoudre le plus vite possible, avec un chrono à la milliseconde et un compteur de coups.

Le jeu a été pensé pour tourner sur des machines modestes, jusqu'au 286 sans coprocesseur.

## Captures d'écran

![Une partie complète de DosCube](docs/screenshots/cube.gif)

*Une partie complète, du mélange à la résolution.*

| Écran principal | Cube mélangé | Cube résolu |
|---|---|---|
| ![Écran principal](docs/screenshots/MainScreen.png) | ![Cube mélangé](docs/screenshots/ShuffledCube.png) | ![Cube résolu](docs/screenshots/SolvedCube.png) |

### Fenêtre « À propos / aide » en trois langues

| English | Français | Deutsch |
|---|---|---|
| ![Fenêtre À propos en anglais](docs/screenshots/EnglishAbout.png) | ![Fenêtre À propos en français](docs/screenshots/FrenchAbout.png) | ![Fenêtre À propos en allemand](docs/screenshots/GermanAbout.png) |

## Fonctionnalités

* **Cube 3D complet** : 26 pièces, rendu en mode 13h, 10h ou 0Dh avec élimination des faces cachées et tri en profondeur.
* **Rotation de la vue en trackball** : le cube suit le pointeur quelle que soit la face présentée, sans inversion de sens.
* **Toutes les tranches** : les six faces extérieures et les trois tranches centrales se tournent d'un simple glissement de souris, avec animation.
* **Mélange aléatoire** : 30 à 40 rotations aléatoires, sur n'importe quelle tranche, animées rapidement.
* **Détection de victoire** : le jeu reconnaît un cube résolu, quelle que soit son orientation (les tranches centrales déplacent les centres).
* **Compteur de coups** : il ne compte que les coups joués après le mélange.
* **Chrono de précision** : affiché au format `mm:ss,mmm`, lu sur le compteur matériel du PIT (résolution inférieure à la microseconde), il démarre au premier coup et s'arrête à la victoire.
* **Annuler / refaire** : historique de 512 coups parcourable dans les deux sens, à la souris ou au clavier. Un nouveau coup après un retour en arrière remplace les coups restants.
* **Trois langues** : anglais, français et allemand, choisies automatiquement d'après le code pays DOS (`INT 21h`, fonction 38h), modifiables par option de ligne de commande ou à la volée avec la touche `L`.
* **Détection du processeur** : sur 286, le jeu raccourcit automatiquement les animations. Réglable avec `/C:`.
* **Aide et à propos** : option `/?` en ligne de commande, et fenêtre intégrée (bouton `?` ou touche `F1`) qui rappelle les commandes.
* **Confirmation avant de quitter** lorsqu'une partie est en cours.
* **Rendu optimisé** : arithmétique entière en point fixe (aucun coprocesseur nécessaire), mises à jour partielles de l'écran, curseur de souris dessiné par le programme pour éviter tout scintillement.

## Configuration requise

| Élément | Requis |
|---|---|
| Système | MS-DOS 3.0 ou supérieur, ou compatible (DOSBox, FreeDOS...). Avant la version 3.0, la langue ne peut pas être détectée et le jeu reste en anglais |
| Processeur | 80286 ou supérieur. Le code est compilé en instructions 286, aucun coprocesseur n'est nécessaire |
| Affichage | **VGA**, **MCGA** ou **EGA couleur** (le 640×350 demande 256 Ko et un écran 350 lignes) |
| Souris | Pilote compatible Microsoft (`INT 33h`), **2 boutons** minimum |
| Mémoire | Quelques centaines de Ko de mémoire conventionnelle (le tampon d'écran seul occupe 64 Ko) |

Le jeu a été testé sous DOSBox et sous 86Box en émulant un 286, un 386SX et un 486. Si le jeu détecte à tort un 286 (par exemple sous un gestionnaire de mémoire comme EMM386, qui place le processeur en mode virtuel), il suffit de forcer la vitesse avec `/C:FAST`.

## Comment jouer

### Souris

| Action | Effet |
|---|---|
| **Clic droit maintenu + déplacement** | Oriente le cube : la face tournée vers vous suit le pointeur |
| **Clic gauche maintenu sur une face, puis glisser** | Tourne de 90° la tranche qui contient la pièce visée, dans le sens du glissement |
| Bouton **Mélanger** (en bas à droite) | Lance un mélange aléatoire |
| Boutons **←** et **→** (en bas au centre) | Annule / refait le coup précédent / suivant |
| Bouton **?** (en haut à droite) | Ouvre la fenêtre d'aide et à propos |
| Bouton **X** (en haut à droite) | Quitte le jeu |

La tranche tournée dépend de l'endroit où l'on clique et de la direction du glissement. Cliquer sur un coin ou une arête et glisser le long d'une direction tourne la couche extérieure correspondante, glisser dans l'autre direction tourne la tranche centrale. Cliquer sur le centre d'une face tourne une tranche centrale.

### Clavier

| Touche | Effet |
|---|---|
| `M` | Mélanger |
| `U` ou `←` | Annuler le dernier coup |
| `R` ou `→` | Refaire le coup annulé |
| `L` | Changer de langue (EN → FR → DE) |
| `F1` ou `?` | Aide et à propos |
| `Échap` | Quitter (avec confirmation si une partie est en cours) |

### Déroulement d'une partie

1. Cliquez sur **Mélanger** (ou appuyez sur `M`). Le cube se mélange en quelques secondes.
2. Jouez votre premier coup : le chrono démarre et le compteur de coups commence à compter.
3. Annuler et refaire ne comptent pas comme des coups, et le chrono continue de tourner. Il est mis en pause quand la fenêtre d'aide ou la confirmation de sortie est ouverte.
4. Quand les six faces sont chacune d'une seule couleur, le chrono s'arrête et le nombre de coups s'affiche en jaune. Les boutons annuler / refaire sont alors désactivés jusqu'au prochain mélange.

### Mode vidéo automatique

| Carte | 286 et 386 | 486 et plus |
|---|---|---|
| VGA | 320×200, 256 couleurs (13h) | 640×350 (10h) |
| EGA 256 Ko | 320×200, 16 couleurs (0Dh) | 640×350 (10h) |
| EGA 64 ou 128 Ko, ou écran CGA | 320×200 (0Dh) | 320×200 (0Dh) |
| MCGA | 320×200 (13h) | 320×200 (13h) |

`/C:SLOW` fait choisir le mode des processeurs lents. En 0Dh, l'orange est rendu par un damier rouge et jaune. Sous un gestionnaire de mémoire (EMM386), le processeur peut être mal détecté : utilisez alors `/V:`.

### Options de ligne de commande

```
DOSCUBE [/L:EN|FR|DE] [/C:AUTO|SLOW|FAST] [/V:AUTO|13|10|0D] [/?]
```

| Option | Effet |
|---|---|
| `/L:EN`, `/L:FR`, `/L:DE` | Force la langue (par défaut : d'après le code pays DOS, anglais sinon) |
| `/C:AUTO` | Détecte le processeur : animations courtes sur 286 (**par défaut**) |
| `/C:SLOW` | Force les animations courtes |
| `/C:FAST` | Force les animations normales |
| `/V:AUTO` | Choisit le mode vidéo d'après la carte et le processeur (**par défaut**) |
| `/V:13` | Force le mode 320×200 en 256 couleurs (VGA, MCGA) |
| `/V:0D` | Force le mode 320×200 en 16 couleurs (EGA, VGA) |
| `/V:10` | Force le mode 640×350 (VGA, EGA 256 Ko) |
| `/?`, `-?`, `/H` | Affiche l'aide dans la langue courante et quitte |

## Compilation

### Prérequis

* **DOSBox**, ou une variante (DOSBox-X, DOSBox Staging...).
* Le dossier d'installation de **Borland C++ 3.1** (`BORLANDC`), avec ses sous-dossiers :
  ```text
  BORLANDC/
  ├── BIN/
  ├── INCLUDE/
  ├── LIB/
  └── BGI/
  ```

Ce dossier peut être placé **n'importe où** sur votre machine, de préférence seul dans un dossier dédié. Le réglage utilisateur `borland.path` désigne le dossier **qui contient** `BORLANDC`, et non `BORLANDC` lui-même (voir ci-dessous).

Pour la compilation, deux lecteurs sont montés dans DOSBox :

| Lecteur | Contenu |
|---|---|
| `C:` | le dossier qui contient `BORLANDC` |
| `D:` | le dossier racine du projet |

Les tâches VS Code font ce montage automatiquement, et le compilateur se trouve ainsi dans `C:\BORLANDC`, son emplacement habituel sur un PC sous DOS, attendu par le makefile (`BC_PATH = C:\BORLANDC`).

### Avec Visual Studio Code

Les chemins propres à votre machine (DOSBox et Borland) se définissent dans vos réglages **utilisateur** : `Ctrl+Shift+P`, puis `Preferences: Open User Settings (JSON)`. Ajoutez les lignes qui correspondent à votre système.

Dans ces exemples, `BORLANDC` se trouve dans le dossier `Outils` (ou `outils`).

Sous Windows :

```json
"dosbox.windows.installPath": "C:\\Chemin\\Vers\\DOSBox",
"dosbox.windows.executableName": "dosbox.exe",
"borland.path": "C:\\Chemin\\Vers\\Outils"
```

Sous Linux (chemin absolu, sans `~`) :

```json
"dosbox.linux.binaryName": "dosbox",
"borland.path": "/home/<nom>/dev/outils"
```

Pour une autre variante de DOSBox, adaptez le nom de l'exécutable (par exemple `dosbox-x.exe`).

Ne recopiez pas ces réglages dans `.vscode/settings.json` : un réglage du projet est prioritaire sur celui de l'utilisateur. Le fichier du projet désigne seulement la configuration de DOSBox à utiliser, `DOSBOX.CONF`, à la racine. Pour essayer l'affichage EGA, vous pouvez y activer la ligne `machine=ega` à la place de `machine=svga_s3`.

Tâches disponibles (`Ctrl+Shift+P`, puis `Tasks: Run Task` ou `Tâches : exécuter la tâche`) :

| Tâche | Effet |
|---|---|
| Compiler sous Borland C++ 3.1 - DEBUG (DOSBox) | Version de débogage (tâche de build par défaut, `Ctrl+Shift+B`) |
| Compiler sous Borland C++ 3.1 - RELEASE (DOSBox) | Version optimisée |
| Exécuter l'application DOS | Lance le jeu |
| Nettoyer le projet DOS (Clean) | Supprime les fichiers produits |
| Ouvre DOS | Ouvre DOSBox dans le dossier `BUILD` |

Avant une compilation, la tâche de préparation vérifie que `borland.path` contient bien le compilateur et crée les dossiers `BUILD` et `OBJ`. L'exécutable est produit dans `BUILD\DOSCUBE.EXE` et le journal de compilation dans `BUILD\LOG.TXT`.

### Avec le makefile, sans VS Code

Dans DOSBox, en adaptant les deux chemins :

```text
mount c /chemin/vers/outils
mount d /chemin/vers/doscube
set PATH=%PATH%;c:\borlandc\bin
d:
cd project
make
```

La commande `make` produit la version Release (modèle medium, optimisation vitesse). `make -DDEBUG` produit une version de débogage avec contrôle du dépassement de pile (`-N`). `make clean` supprime les objets et l'exécutable. Les dépendances sur les fichiers d'en-tête sont gérées automatiquement. Les dossiers `BUILD` et `OBJ` doivent exister.

Sur une machine DOS réelle avec Borland dans `C:\BORLANDC`, aucune adaptation n'est nécessaire : copiez les dossiers `SRC`, `PROJECT`, `BUILD` et `OBJ` en gardant leur arborescence, par exemple sur une disquette. Si Borland est installé ailleurs, modifiez la ligne `BC_PATH` de `PROJECT\makefile` et les répertoires du projet de l'IDE.

### Avec l'IDE Borland C++

1. Montez les lecteurs comme ci-dessus, puis lancez `BC` depuis le dossier `PROJECT`.
2. Ouvrez le projet `DOSCUBE.PRJ`.
3. Lancez la compilation (*Compile > Build all*).

## Organisation du code

| Fichier | Rôle |
|---|---|
| `main.cpp` | Boucle principale, gestion de la souris et du clavier, déroulement d'une partie |
| `cube.cpp` / `cube.h` | Modèle du cube (26 pièces), rotations des tranches, mélange, détection de victoire |
| `control.cpp` / `control.h` | Entrées : souris, clavier, boutons, et interprétation des glissements sur une face (computeMove) |
| `video.cpp` / `video.h` |	Modes graphiques 13h, 10h et 0Dh : détection de la carte, choix, passage et restauration du mode, synchronisation verticale |
| `egagfx.cpp` / `egagfx.h` | Primitives des modes 10h et 0Dh (mémoire en 4 plans) |
| `renderer.cpp` / `renderer.h` | Rendu 3D en entiers, remplissage des faces, boutons, texte, curseur, orientation de la vue |
| `mouse.cpp` / `mouse.h` | Pilote de souris (`INT 33h`) |
| `history.cpp` / `history.h` | Historique des coups (annuler / refaire) |
| `timer.cpp` / `timer.h` | Chrono à la milliseconde (PIT et ticks du BIOS) |
| `lang.cpp` / `lang.h` | Textes en trois langues, choix de la langue par code pays DOS |
| `options.cpp` / `options.h` | Options de ligne de commande, aide |
| `cpu.cpp` / `cpu.h` | Détection de la classe du processeur |
| `about.cpp` / `about.h` | Fenêtres « À propos / aide » et confirmation de sortie |

## Crédits

* **Développement :** Telev, avec l'aide d'un agent IA.
* **Licence :** le code source est publié sous [The Unlicense](LICENSE) (domaine public)