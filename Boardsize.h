#ifndef BOARDSIZE_H
#define BOARDSIZE_H

#include <ncurses.h>
//vakio koot
#define SMALL_BOARD (BoardSize){25, 16}
#define LARGE_BOARD (BoardSize){40, 45}


//tyyppimäärittelyt struct
typedef struct{
      int rows;
      int cols;
    } BoardSize;


typedef struct {
  int current;
  int future;
} cell;


//tyyppimäärittelyt enum
//enumin avulla pystyy käyttämään nimiä eikä numeroita, jonka takia selkeempäö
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
  Glider = 2,
  SavedGame =3
} ready;


// menuu.c:ssä määritellyt funktiot 
GameMode PopulationMenu(void);
BoardSize Boardsize(void);
Biome BiomeMenu(void);
int loadPattern(const char *filename, int rows, int cols, cell board[rows][cols]);
int savePattern(const char *filename, int rows, int cols, cell board[rows][cols]);
void saveConfig(const char *filename, BoardSize size, GameMode mode, Biome biome, int gens);
int askRounds(void);
int HandleEndGame(int rows, int cols, cell board[rows][cols]);
int loadConfig(const char *filename);
// gameoflife1.c:ssä määritellyt funktiot 
void start_game(BoardSize size, GameMode mode, Biome Biome, cell board[size.rows][size.cols]);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);

//extern globaalit muuttujat
// "extern" sana kertoo kaikille muille tiedostoille, että "nämä muuttujat
// ovat olemassa, voitte käyttää niitä."
extern int maxGenerations;
extern BoardSize selected_board;
extern GameMode selected_mode;
extern Biome selected_biome;

#endif

