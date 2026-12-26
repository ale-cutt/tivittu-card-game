# Tivittu — Sicilian Card Game Engine in C

This is my first major software project, developed in standard C as it was the first language I mastered, and as a way to challenge myself with low-level systems concepts. Most of the data structures and algorithms were designed and implemented from scratch by applying the foundations learned during my Computer Engineering coursework at **Politecnico di Torino**. While the project is still evolving, this release represents a complete, playable milestone.

A desktop implementation of **Tivittu**, a traditional Sicilian shedding card game, built using **Raylib** and **Raygui**. The project focuses on deterministic state management, manual heap memory lifecycle, and strict separation between core game rules and immediate-mode GUI rendering.

<p align="center">
  <img src="assets/menu.png" alt="Tivittu Main Menu" width="500">
</p>

<p align="center">
  <img src="assets/gameplay.png" alt="Tivittu Gameplay" width="500">
</p>

---

## Engineering & Architectural Highlights

* **Modular Architecture & Separation of Concerns:** The codebase is decoupled into distinct logical layers—deck/card primitives (`decks`), rule validation and state transitions (`game_state`), and immediate-mode graphics/hitbox handling (`render`).
* **Deterministic Finite State Machine (FSM):** Turn flow, player inputs, card accumulation rules, and computer responses are driven by a central `GameState` structure, preventing invalid state transitions.
* **Manual Memory Management:** Dynamic data structures (decks, hands, and table piles) are explicitly allocated and freed (`GameStateFree`) with deterministic ownership rules to prevent memory leaks and dangling pointers.
* **Heuristic CPU Opponent:** Implements an automated opponent (`manageComputerTurn`) capable of evaluating valid suit/accumulation plays based on current table constraints.

---

## Project Structure

```text
Tivittu/
├── CMakeLists.txt          # CMake build configuration
├── main.c                  # Application entry point & main game loop
├── decks.h / decks.c       # Card representations, deck initialization, and shuffling
├── game_state.h / .c       # Core state machine, rule validation, turn logic & CPU AI
├── player.h / .c           # Using a semi-object oriented paradigm, encapsulating players in one object
├── render.h / render.c     # Raylib rendering pipeline, asset loading & UI hitboxes
├── raygui.h                # Single-header immediate-mode GUI library
└── assets/
    └── Carte_Siciliane/    # Card textures and back-cover sprite
```

## Game Rules Overview (Domain Logic)

Tivittu is played with a 40-card Italian (Sicilian) deck across four suits (*Denari, Coppe, Spade, Bastoni*).

The goal is to empty your own deck by drawing a card and placing it according to strict priority rules:
* **Suit Accumulation (Highest Priority):** A card can be placed on one of the four suit piles if it follows ascending numerical order (starting from 1). If available, this move must always take priority over any other pile, and it grants the player an extra draw.
* **Opponent's Accumulation (Medium Priority):** A card can be placed on the opponent's discard pile if its rank (regardless of suit) is one value above or below the top card. This takes priority over your own accumulation pile (but not over suit piles) and also grants an extra draw.
* **Personal Accumulation (Lowest Priority):** You may place a card on your own pile only when no other valid moves exist, which ends your turn. Placing a card here while a higher-priority move is available triggers a **"Tivittu"** penalty.

Full traditional rules: [Wikipedia — Ti vitti](https://it.wikipedia.org/wiki/Ti_vitti)

## Build and Run

### Prerequisites
* A C compiler supporting C11 or later (`clang` or `gcc`)
* **CMake** (≥ 3.15)
* **Raylib** installed on your system (e.g., via `brew install raylib` on macOS or your Linux package manager)

### Compilation (CLI)

```bash
git clone https://github.com/ale-cutt/tivittu-card-game.git
cd tivittu-card-game
cmake -B build
cmake --build build
./build/Tivittu
```

*(Alternatively, open the root directory directly in **CLion**, let CMake load the configuration, and run the `Tivittu` target.)*

## Credits and Disclaimer

This project was developed strictly for educational purposes and as a personal portfolio piece.

* **Libraries:** Graphic rendering and the user interface were built using the open-source libraries [Raylib](https://www.raylib.com/) and [Raygui](https://github.com/raysan5/raygui).
* **Artificial Intelligence:** The software architecture, state machine, and core C game logic were developed by me. To optimize development time, I used generative AI tools as pair-programming support for the graphical interface layout boilerplate and debugging.
* **Graphical Assets (Disclaimer):** The images of the Sicilian playing cards located in the `assets/` directory were sourced online ([front illustrations by Maurizio Grillo](https://www.deviantart.com/mauriziogrillo/art/Carte-Siciliane-625754565)) and are used exclusively for non-profit, non-commercial, educational purposes. All rights to the original illustrations belong to their respective authors and/or publishers. If you are the copyright holder and wish for these assets to be removed, please contact me and I will take them down immediately.
