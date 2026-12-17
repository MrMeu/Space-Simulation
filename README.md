# Space Simulation 🌌
 
Un simulateur de gravitation 2D écrit en **C** avec **SDL2**. Les astres s'attirent mutuellement selon la loi de la gravitation universelle de Newton : placez une Terre, une Lune et quelques objets, puis regardez-les orbiter, se croiser ou entrer en collision.
 
> **Statut :** projet en cours de développement (projet personnel / d'apprentissage).
 
## Fonctionnalités
 
- **Gravitation entre tous les astres** : chaque corps est attiré par tous les autres, en fonction de sa masse et de la distance.
- **Trajectoires** : chaque astre laisse une traînée colorée (les 500 dernières positions).
- **Zoom** à la molette de la souris.
- **Caméra qui suit un astre** : clic gauche sur un astre pour centrer la vue sur lui.
- **Pause / reprise** de la simulation avec la touche `P`.
- **Collisions** : lorsque deux astres se touchent, le plus massif absorbe l'autre (masse, vitesse et rayon mis à jour) et le plus léger est détruit.
- **Informations en direct** : coordonnées et vitesse affichées à côté de chaque astre.
- Rendu accéléré avec VSync, fenêtre de 1000×1000 px intitulée « SPACE ».
 
## Commandes
 
| Action | Commande |
| ------ | -------- |
| Zoomer / dézoomer | Molette de la souris |
| Suivre un astre | Clic gauche sur l'astre |
| Arrêter le suivi | Clic gauche dans le vide |
| Pause / reprise | Touche `P` |
| Quitter | Fermer la fenêtre |
 
 
### Prérequis
 
- Un compilateur C : **GCC via MinGW** (le projet est configuré pour Windows)
- [SDL2](https://github.com/libsdl-org/SDL/releases) et [SDL2_ttf](https://github.com/libsdl-org/SDL_ttf/releases)
 
Le dépôt contient déjà les en-têtes (`include/SDL2`), les bibliothèques (`lib`) et les DLL (`SDL2.dll`, `SDL2_ttf.dll`) ainsi que la police `DejaVuSans-Bold.ttf` : sous Windows, aucune installation supplémentaire n'est nécessaire.
 
### Lancer directement (Windows)
 
Un exécutable précompilé est fourni :
 
```bash
./main.exe
```
 
### Compiler depuis les sources
 
```bash
git clone https://github.com/MrMeu/Space-Simulation.git
cd Space-Simulation
gcc *.c -o main.exe -Iinclude -Llib -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
./main.exe
```
 
> ⚠️ Lancez toujours l'exécutable **depuis la racine du projet** : la police `DejaVuSans-Bold.ttf` et les DLL sont chargées avec des chemins relatifs.
 
**Linux / macOS** (après avoir installé SDL2 et SDL2_ttf avec votre gestionnaire de paquets) :
 
```bash
gcc *.c -o main $(sdl2-config --cflags --libs) -lSDL2_ttf -lm
./main
```
 
## Configurer la simulation
 
Les astres sont créés dans `main.c` avec `init_planete` :
 
```c
Planete terre = init_planete("Terre", 500, 500, 0, 0, 6.64*powf(10,24), 0, 0, 255, 20, pt_nb_planete, tab_planete);
```
 
| Paramètre | Signification |
| --------- | ------------- |
| `nom` | Nom de l'astre (doit être **unique**) |
| `coord0`, `coord1` | Position initiale (x, y) en pixels |
| `vitesse0`, `vitesse1` | Vitesse initiale (x, y) |
| `masse` | Masse de l'astre |
| `color0..2` | Couleur RGB |
| `radius` | Rayon d'affichage en pixels |
 
La simulation de départ contient la **Terre**, la **Lune** et deux objets de test (`x` et `r`). Décommentez ou ajoutez des lignes `init_planete` pour créer d'autres astres.
 
> Le tableau d'astres est alloué pour **10 astres maximum** 
 
## Structure du projet
 
```
.
├── main.c               Boucle principale, initialisation SDL, création des astres
├── planete.c / .h       Structure Planete, gravité, collisions, trajectoires, affichage, caméra
├── event.c / .h         Gestion des événements souris (molette, clic)
├── DejaVuSans-Bold.ttf  Police utilisée pour l'affichage du texte
├── main.exe             Exécutable précompilé (Windows)
├── SDL2.dll, SDL2_ttf.dll
├── include/SDL2/        En-têtes SDL2
├── lib/                 Bibliothèques SDL2
└── bin/                 DLL et scripts SDL2
```
 
## Comment ça marche
 
À chaque image, pour chaque astre :
 
1. on calcule la force gravitationnelle exercée par tous les autres astres (`F = G·m₁·m₂ / d²`, avec une échelle pixels → distance réelle) ;
2. on en déduit l'accélération, que l'on ajoute à la vitesse, puis la vitesse à la position ;
3. on enregistre la position dans la trajectoire ;
4. on détecte les collisions grâce aux hitbox (`SDL_HasIntersection`) ;
5. on dessine l'astre, sa traînée et ses informations.
 
## Limites connues et pistes d'amélioration
 
- [ ] Le zoom et le suivi de la caméra pourraient être plus précis.
- [ ] Le texte est recréé (police ouverte/fermée) à chaque image pour chaque astre : à optimiser.
- [ ] Nombre d'astres limité à 10.
- [ ] Ajouter des astres à la souris pendant la simulation.
- [ ] Afficher une aide des commandes à l'écran.
- [ ] Ajouter un fichier `Makefile` ou `CMakeLists.txt` pour compiler plus facilement.

## Auteur
 
[MrMeu](https://github.com/MrMeu)
