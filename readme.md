# BMP_IL / BMP Image Loader.

Ce petit projet est un visualiseur d'images haute résolution (4K, 8K, 12K) au format **BMP**, développé en C avec la bibliothèque **SDL3**. Il a été conçu dans le but d'explorer la manipulation de surfaces et de textures graphiques via le GPU.

## 🚀 Fonctionnalités
*   **Chargement BMP :** Support natif du format Bitmap.
*   **Auto-Scaling :** Redimensionnement automatique de l'image pour s'adapter à 90% de la taille de votre écran tout en conservant l'aspect ratio original.
*   **Accélération Matérielle :** Utilisation des textures SDL3 pour un rendu fluide même sur de très hautes résolutions.
*   **Gestion des signaux :** Fermeture propre du programme via l'interface ou par un signal d'interruption (`Ctrl+C`).

## 📁 Structure du Projet
- .
- ├── img/        # Dossier contenant les images de test (.bmp)
- ├── src/        # Code source (main.c)
- ├── Makefile    # Script de compilation
- └── readme.md   # Documentation

## 🛠️ Prérequis
*   **GCC** (ou un autre compilateur C)
*   **SDL3** installé sur votre système. _(sudo apt install libsdle3-dev)_
*   **Make** pour utiliser le Makefile fourni.

## 🏗️ Compilation
Pour compiler le projet, utilisez la commande suivante à la racine :
```bash
make
```

## 🖥️ Utilisation

Lancez l'exécutable en passant le chemin de l'image souhaitée en argument :
```Bash
./BMP_ImageLoader img/4K.bmp
```

## 💡 Détails Techniques

Le programme suit le flux logique suivant :

1.    Initialisation du sous-système Vidéo de SDL3.

2.    Récupération des dimensions de l'écran pour définir une taille de fenêtre optimale.

3.    Chargement de l'image en Surface (mémoire RAM).

4.    Conversion de la surface en Texture (mémoire VRAM) pour le rendu GPU.

5.    Boucle d'événements pour gérer l'affichage et la fermeture.


## 🗃️ Fonction dans le projet

- `SDL_Init` (SDL_INIT_VIDEO): Initialise le sous-système d'affichage de la SDL. Indispensable avant toute autre opération graphique.
- `SDL_GetCurrentDisplayMode`: Permet de récupérer la résolution actuelle de ton écran (ex: 1920x1080) pour adapter la fenêtre.
- `SDL_LoadBMP`: Charge le fichier .bmp depuis le disque dur vers la RAM sous forme de SDL_Surface.
- `SDL_CreateWindow`: Crée la fenêtre système aux dimensions calculées pour accueillir l'image.
- `SDL_CreateRenderer`: Crée le moteur de rendu (Renderer). C'est lui qui fait le pont avec la carte graphique (GPU).
- `SDL_CreateTextureFromSurface`: Transfère les pixels de la RAM (Surface) vers la mémoire vidéo (VRAM) (Texture) pour un affichage ultra-rapide.
- `SDL_PollEvent`: Scrute les actions de l'utilisateur (clavier, souris, fermeture de fenêtre) sans bloquer le programme.
- `SDL_RenderClear`: Efface le contenu actuel du rendu pour préparer l'affichage de la nouvelle image.
- `SDL_RenderTexture`: "Copie la texture sur le moteur de rendu. Comme les paramètres srcrect et dstrect sont à NULL, l'image s'étire automatiquement à la taille de la fenêtre."
- `SDL_RenderPresent`: Rafraîchit l'écran pour afficher tout ce qui a été dessiné précédemment."
- `SDL_Destroy*`: Une série de fonctions (_Surface_, _Texture_, _Renderer_, _Window_) qui libèrent proprement la mémoire pour éviter les fuites de RAM.


_Projet réalisé dans le but d'apprendre et d'utiliser une nouvelle bibliotheque graphique (SDL3)._
