# 🐤 Flappy Bird – SDL2 Edition

Un mini-jeu **Flappy Bird** développé en **C**, utilisant **SDL2**, **SDL2_image** et **SDL2_mixer**.

## 🎮 Aperçu du jeu

- Contrôlez un oiseau qui doit éviter des pipes.
- Appuyez sur `ESPACE` pour faire voler l’oiseau.
- Un point est marqué à chaque pipe traversé.
- Sons intégrés pour le saut et la réussite.

---

## 📁 Structure du projet

flappy-bird-SDL/
├── main.c
├── Makefile
├── images/
│ ├── bird.png
│ ├── pipe_haut.png
│ ├── pipe_bas.png
│ └── fond.png
├── son/
│ ├── jump.wav
│ └── success.wav
└── README.md
└── LICENSE


---

## 🛠️ Compilation

### Prérequis :
- SDL2
- SDL2_image
- SDL2_mixer

### Instructions :

```bash
make
./flappy

📦 Installer les bibliothèques SDL (Linux)

sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev

🎨 Crédits

Développé par : timain546
Inspiré du jeu Flappy Bird
⚖️ Licence

Ce projet est mis à disposition sous la licence MIT.
Voir le fichier LICENSE pour plus d’informations.