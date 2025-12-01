#ifndef BOARDSIZE_H
#define BOARDSIZE_H
#include <ncurses.h>
/**
 * @file Boardsize.h
 * @brief Constants, data types, and function declarations for the game.
 * @author e2402230
 */


// Standard sizes
#define SMALL_BOARD (BoardSize){25, 16}
#define LARGE_BOARD (BoardSize){40, 45}

/**
 * @brief Defines the size of the game board.
 */
typedef struct{
      int rows; /**< Number of rows */
      int cols; /**< Number of columns */
    } BoardSize;

/**
 * @brief State of a single cell.
 */
typedef struct {
  int current; /**< Cell state in the current generation (0=empty, 1=alive, 2=fast) */
  int future;  /**< Calculated state for the next generation */
} cell;

/**
 * @brief Game modes defining birth rules.
 */
typedef enum {
  NORMAL_MODE = 1, /**< Only normal (blue) cells are born */
  FAST_MODE= 2,    /**< Only fast (red) cells are born */
  BOTH_MODE = 3    /**< Both cell types can be born */
} GameMode;

/**
 * @brief Biomes affecting survival rules.
 */
typedef enum {
    BIOME_SNOW = 0,   /**< Snow biome: stricter survival rules */
    BIOME_FOREST = 1, /**< Forest biome: looser rules */
    BIOME_BOTH = 2    /**< Split biome: Top is Forest, Bottom is Snow */
} Biome;

/**
 * @brief Preset patterns for the file menu.
 */
typedef enum{
  Blinker = 1,
  Glider = 2,
  SavedGame = 3
} ready;

// Functions defined in menuu.c
GameMode PopulationMenu(void);
BoardSize Boardsize(void);
Biome BiomeMenu(void);
int askRounds(void);

// File handling
int loadPattern(const char *filename, int rows, int cols, cell board[rows][cols]);
int savePattern(const char *filename, int rows, int cols, cell board[rows][cols]);
void saveConfig(const char *filename, BoardSize size, GameMode mode, Biome biome, int gens);
int loadConfig(const char *filename);

// Functions defined in gameoflife1.c
int HandleEndGame(int rows, int cols, cell board[rows][cols]);
void start_game(BoardSize size, GameMode mode, Biome Biome, cell board[size.rows][size.cols]);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);

// Extern global variables
// "extern" tells other files that these variables exist elsewhere.
extern int maxGenerations;
extern BoardSize selected_board;
extern GameMode selected_mode;
extern Biome selected_biome;

#endif

