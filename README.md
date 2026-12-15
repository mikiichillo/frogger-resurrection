# 🐸 Frogger Resurrection

A terminal remake of the classic arcade game **Frogger**, written in C with the **ncurses** library.

Guide the frog across a river full of moving crocodiles and reach all five dens before time runs out, while dodging crocodile projectiles and fighting back with grenades.

The game is implemented **twice**, using two different concurrency models:

| Version | Folder | How entities run | Communication |
|---|---|---|---|
| Processes | [`versione-processi/`](./versione-processi) | Each entity is a separate process (`fork`) | Pipes |
| Threads | [`versione-threads/`](./versione-threads) | Each entity is a separate thread (`pthread`) | Shared buffer with semaphores, mutexes and condition variables |

The gameplay is the same in both versions.

---

## Gameplay

- Move the frog from the bottom bank to the **5 dens** at the top.
- The river is made of **11 lanes**, each with its own speed and direction. Use the **crocodiles** as rafts: if the frog falls into the water, it drowns.
- Crocodiles randomly **shoot projectiles** that can kill the frog.
- The frog can throw **grenades** (max 2 at a time) to destroy incoming projectiles.
- Each round (*manche*) lasts at most **180 seconds**.
- You start with **5 lives**.

### Scoring

| Event | Points |
|---|---|
| Round won (frog reaches a den) | +100 |
| Time left at the end of a round | +10 per second |
| Crocodile projectile destroyed by a grenade | +50 |
| Round lost | −300 |
| Lives left at the end of the game | +500 per life |

---

## Controls

| Key | Action |
|---|---|
| ← → | Move sideways (1 column) |
| ↑ ↓ | Jump forward / backward (one row of the river) |
| `Space` | Throw a grenade |
| `P` | Pause / resume |
| `ESC` | End the game |
| ↑ ↓ + `Enter` | Navigate the main menu |

The main menu offers **Play**, **Controls**, **Credits** and **Exit**.

---

## Requirements

- A Unix-like system (Linux or macOS)
- `gcc`
- `make`
- The **ncurses** development library
- POSIX threads (`pthread`), included with most toolchains
- A terminal with **color support**, large enough for the playfield (a maximized window is recommended)

Install ncurses if needed:

```bash
# Debian / Ubuntu
sudo apt install build-essential libncurses-dev

# macOS (Homebrew)
brew install ncurses
```

---

## Build and run

Clone the repository:

```bash
git clone https://github.com/mikiichillo/frogger-resurrection.git
cd frogger-resurrection
```

### Threads version

```bash
cd versione-threads
make
./frogger.out
```

### Processes version

```bash
cd versione-processi
make
./frogger.out
```

To remove the object files, run `make clean`.

---

## Project structure

Both folders share the same layout. The threads version adds `thread_sync.c/.h`.

```
versione-threads/
├── main.c           # Game loop, collisions, scoring, rounds, end screen
├── menu.c/.h        # Main menu, controls and credits screens
├── rana.c/.h        # Frog: input handling and drawing
├── coccodrillo.c/.h # Crocodiles: movement per lane and projectile firing
├── granata.c/.h     # Grenades thrown by the frog
├── proiettile.c/.h  # Projectiles shot by crocodiles
├── tane.c/.h        # Dens
├── entities.c/.h    # Shared data structures (Entity, Corsia, ...)
├── macro.c/.h       # Game constants (lanes, lives, points, speeds, colors)
├── librerie.h       # Common includes
├── thread_sync.c/.h # Semaphores, mutexes and the shared buffer (threads only)
└── makefile
```

### How it works

- **Processes version:** the main process acts as the game engine. The frog, crocodiles, grenades and projectiles are child processes that send their state to the parent through pipes. The parent updates the game state and redraws the screen.
- **Threads version:** the same entities are threads that write their updates into a shared buffer protected by semaphores (`semLiberi` / `semOccupati`) and mutexes, following a producer/consumer pattern. The main thread consumes the buffer, handles collisions and draws the screen.

### Tuning the game

Most gameplay parameters live in `macro.h`, for example:

```c
#define N_VITE 5                // starting lives
#define MAX_DUR_MANCHE 180      // round duration (seconds)
#define MAX_COCCODRILLI_CORSIA 3
#define N_GRANATE 2             // grenades on screen at once
#define MAX_PROIETTILI 15
#define VEL_CORSIE 3, 2, 1, 4, 7, 4, 3, 1, 2, 3, 2   // speed of each lane
#define PROB_SPARO_PROIETTILE 70 // higher = crocodiles shoot less often
```

---

## Notes

- The game UI and code comments are in **Italian**.
- The window size is read from the terminal at startup, so resize the terminal *before* launching the game.

---

## Authors

- Michele Chillotti [@mikiichillo](https://github.com/mikiichillo)
- Diego Serra [@diiego-s](https://github.com/diiego-s)
