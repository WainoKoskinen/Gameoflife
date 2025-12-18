# Game

Game of Life project, developed in C using the ncurses library for a graphical terminal interface. The game extends the classic rules with multiple cell populations, dynamic biomes, and a complete save/load system.

Cell Types:
Normal Cells (Blue): Follow standard Game of Life rules.
Fast Cells (Red): Follow a modified set of rules, simulating a different species.
Populations compete for empty space based on dominance rules.

Biomes:
Snow: A harsh environment with white background. Cells require strict conditions (exactly 3 neighbors) to survive.
Forest: A lush environment with green background. Cells survive more easily (2–3 neighbors).
Both: Split-screen mode where the left side acts as Snow and the right side as Forest.

Features:
Board Sizes: Small (16x25) or Large (45x40).
Save and Load: The game state and configuration (rules, biome, generations) can be saved to a file and resumed later.
Spawn patterns like Blinker and Glider.

Includes: Makefile, Ncurses, and Doxyfile.

e2402230, Wäinö Koskinen
