# MemoryX

MemoryX est un jeu de Memory développé en langage C dans le cadre de la SAE 1.02. Il se joue entièrement dans le terminal et propose plusieurs modes de jeu ainsi qu'un adversaire virtuel doté de différents niveaux de difficulté.

## Fonctionnalités

### Modes de jeu

- **Mode duel** : deux joueurs humains jouent à tour de rôle.
- **Mode joueur contre bot** : un joueur affronte une intelligence artificielle.
- **Mode solitaire** : le joueur joue seul contre la montre.

### Plateau de jeu

- Dimensions personnalisables, saisies par l'utilisateur.
- Validation des dimensions : les lignes et les colonnes doivent être impaires afin de laisser une place pour le Joker.
- Mélange aléatoire des cartes avant le début de la partie.
- Plateau représenté dans le terminal grâce à un tableau indexé en deux dimensions.
- Cartes cachées, cartes visibles et cases retirées clairement différenciées.
- Affichage colorisé avec des codes ANSI.

### Règles du jeu

- Chaque paire identifiée est retirée du plateau.
- Les cartes mal associées sont retournées à nouveau.
- Les scores sont mis à jour pendant les parties à deux joueurs.
- Le nombre de paires restantes est suivi jusqu'à la fin de la partie.
- Une carte Joker est placée sur chaque plateau de dimensions impaires.
- Lorsqu'un joueur retourne le Joker :
  - le Joker est échangé avec une autre carte encore active ;
  - le tour est interrompu ;
  - lorsqu'il est tiré en deuxième position, la première carte est masquée.
- En mode solitaire, la durée totale de la partie est affichée.

### Adversaire virtuel

Le bot propose trois niveaux de difficulté :

- **Facile** : sélection aléatoire des cartes disponibles.
- **Normal** : mémorisation des cartes déjà découvertes pour identifier des paires connues.
- **Dieu** : connaissance totale des valeurs du plateau et recherche directe de la carte correspondante.

Le bot possède également une mémoire contenant les positions et les valeurs des cartes qu'il a déjà vues. Cette mémoire est mise à jour pendant la partie puis nettoyée lorsque les paires sont trouvées.

### Interface et options

- Menus interactifs pour choisir le mode de jeu, la difficulté et les paramètres de la partie.
- Affichage du score en mode duel ou contre le bot.
- Affichage du chronomètre en mode solitaire.
- Mode triche permettant d'afficher toutes les cartes du plateau.
- Validation des saisies pour empêcher la sélection :
  - d'indices hors limites ;
  - de cartes déjà retirées ;
  - de cartes déjà visibles ;
  - de deux fois la même position.
- Temps de pause entre les actions du bot pour faciliter le suivi de son comportement.

## Organisation technique

- **Langage** : C
- **Fichier principal** : `SAE1_02.c`
- **Déclarations et constantes** : `fonction.h`
- **Structures de données** :
  - tableau contenant la solution du plateau ;
  - tableau indiquant l'état visible ou caché des cartes ;
  - tableaux séparés pour mémoriser les positions et les valeurs connues du bot ;
  - tableaux de taille maximale définie par la constante `MAX`.
- **Fonctions principales** :
  - initialisation et mélange aléatoire du plateau ;
  - affichage des cartes et des grilles ;
  - gestion des tours, des scores et du Joker ;
  - mémorisation et nettoyage de la mémoire du bot ;
  - sélection des cartes selon le niveau de difficulté.

## Compilation

Depuis la racine du projet :

```bash
gcc SAE1_02.c -o memoryx
```

## Lancement

```bash
./memoryx
```