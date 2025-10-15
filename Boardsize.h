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

#endif

