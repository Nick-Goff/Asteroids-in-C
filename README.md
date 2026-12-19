# Asteroids in C (Raylib Arcade Edition)

A classic arcade **Asteroids** clone built from scratch in **C** using the [Raylib](https://raylib.com) library. This project features modular `.h` / `.c` architecture, zero external asset dependencies, in-memory procedural retro sound synthesis, enemy UFOs, power-ups, hyperspace warp, and persistent high-score saving.

## Features

- **Classic Vector-Style Gameplay:** Momentum-based thrust, rotation, screen wrapping, and 3-tier splitting jagged asteroids.
- **Procedural Retro Audio (`audio.c`):** Synthesizes square-wave laser sweeps, filtered noise explosions, power-up arpeggios, and hyperspace warps directly in memory using Raylib's `Wave` API—no external `.wav` files required.
- **Enemy UFOs:** Large saucers fire in random directions (200 pts), while smaller, faster saucers appear from Wave 2 onward and aim directly at the player (500 pts).
- **Power-Ups & Abilities:**
  - **Rapid Fire (`[R]`):** Hold `Spacebar` for high-rate golden laser bursts.
  - **Energy Shield (`[S]`):** Absorbs one fatal collision with an asteroid, UFO, or enemy projectile.
  - **Hyperspace Warp (`Shift`):** Emergency teleportation to a random screen location with a brief invulnerability window and 3-second cooldown.
- **Full Arcade Loop & Persistence:** Title screen with drifting background asteroids, pause menu (`P`), escalating wave difficulty, camera screen shake, particle bursts, and automatic high-score saving via standard C file I/O (`highscore.dat`).
- **Standalone Windows Binary:** Compiles cleanly into a self-contained `.exe` with a custom embedded `.ico` resource icon.

## Controls

| Key | Action |
| :--- | :--- |
| **`W` / `Up Arrow`** | Thrust forward |
| **`A` / `D` or `Left` / `Right`** | Rotate ship |
| **`Spacebar`** | Fire laser (hold down when Rapid Fire is active) |
| **`Shift`** | Hyperspace warp |
| **`P`** | Pause / Resume game |
| **`M`** | Return to Title Screen (from Pause or Game Over) |
| **`R`** | Restart run (on Game Over) |

## Project Structure

```text
Asteroids-in-C/
├── game.h          # Shared constants, structs, enums, and function declarations
├── main.c          # Core game loop, physics, collision detection, file I/O, and rendering
├── audio.c         # Procedural retro sound effect generators
├── resource.rc     # Windows resource script for embedding the application icon
├── icon.ico        # Custom vector ship application icon
└── README.md       # Project documentation


Build Instructions (Windows / MinGW-w64)


Prerequisites

• Raylib (tested with Raylib 5.x and w64devkit GCC on Windows)

Standard Build
bash:
gcc main.c audio.c -o asteroids.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm


Standalone Release Build (With Custom Icon & No Console Window)

bash: 
windres resource.rc -O coff -o resource.res
gcc main.c audio.c resource.res -o Asteroids_Release.exe -O2 -mwindows -static -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm


License

This project is open source and available under the MIT License.
