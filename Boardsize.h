#ifndef BOARDSIZE_H
#define BOARDSIZE_H

#include <ncurses.h>

typedef struct{
      int rows;
      int cols;
    } BoardSize;

#define SMALL_BOARD (BoardSize){25, 16}
#define LARGE_BOARD (BoardSize){40, 45}

typedef struct {
  int current;
  int future;
} cell;



typedef enum {
  NORMAL_MODE = 1,
  FAST_MODE= 2,
  BOTH_MODE = 3
} GameMode;

typedef enum {
    BIOME_SNOW = 0,
    BIOME_FOREST = 1
} Biome;


typedef enum{
  Blinker = 1,
  Glider = 2
} ready;



GameMode PopulationMenu(void);
BoardSize Boardsize(void);
Biome BiomeMenu(void);

void start_game(BoardSize size, GameMode mode,Biome Biome);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
void start_game(BoardSize size, GameMode mode,Biome Biome);
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);

//extern globaalit muuttujat
extern int maxGenerations;
extern BoardSize selected_board;
extern GameMode selected_mode;
extern Biome selected_biome;

#endif

