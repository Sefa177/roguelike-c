[![C Build CI](https://github.com)](https://github.com)

# ⚔️ Roguelike-C

A modular, procedural dungeon crawler (Roguelike) game engine written from scratch in pure **C (C11)** and **SDL2**.

## ✨ Features
- **Procedural Dungeon Generation (`map.c`):** Randomized non-overlapping rooms, L-shaped corridors, and staircases on every floor.
- **Ray-Cast Field of View (`map.c`):** Real-time 360-degree line-of-sight calculation with fog-of-war memory for explored rooms.
- **Turn-Based Tactical Combat (`combat.c`):** Bump-to-attack melee mechanics, critical strikes, XP progression, and level-up scaling.
- **Enemy AI (`entity.c`):** Line-of-sight pursuit behavior across three enemy tiers: Goblin Scout, Skeleton Guard, and Crimson Dragon.
- **Hybrid Asset Pipeline (`renderer.c`):** Automatically loads custom `.png` sprites from `assets/sprites/` if present, falling back seamlessly to crisp procedural pixel rendering.

## 📂 Project Structure
```text
roguelike-c/
├── Makefile
├── README.md
├── assets/
│   ├── fonts/
│   ├── sprites/
│   └── audio/
├── include/
│   ├── config.h
│   ├── game.h
│   ├── map.h
│   ├── entity.h
│   ├── combat.h
│   ├── input.h
│   └── renderer.h
├── src/
│   ├── main.c
│   ├── game.c
│   ├── map.c
│   ├── entity.c
│   ├── combat.c
│   ├── input.c
│   └── renderer.c
└── build/
```

## 🛠️ Build & Run

### Dependencies (Ubuntu / Debian / Linux Mint)
```bash
sudo apt update && sudo apt install -y build-essential libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev
```

### Compile and Launch
```bash
make run
```

## 🎮 Controls

| Key | Action |
| :--- | :--- |
| **W A S D / Arrow Keys** | Move / Bump-Attack Enemy |
| **Space / .** | Wait a Turn (+1 HP Regen) |
| **E / Enter** | Descend Stairs to Next Floor |
| **R** | Restart New Dungeon Run |
| **ESC / Q** | Quit Game |

## 📄 License
MIT License
