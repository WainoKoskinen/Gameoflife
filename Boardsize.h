#ifndef BOARDSIZE_H
#define BOARDSIZE_H


typedef struct{
      int rows;
      int cols;
    }BoardSize;

#define SMALL_BOARD (BoardSize){16, 16}
#define LARGE_BOARD (BoardSize){25, 30}

typedef struct {
  int current;
  int future;
}Cell;

extern int maxGenerations; 

typedef enum {
  NORMAL_MODE = 1,
  FAST_MODE= 2,
  BOTH_MODE = 3
} GameMode;

GameMode PopulationMenu();
BoardSize Boardsize();
void start_game(BoardSize size, GameMode mode);

#endif

