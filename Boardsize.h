#ifndef BOARDSIZE_H
#define BOARDSIZE_H


typedef struct{
      int rows;
      int cols;
    }BoardSize;

#define SMALL_BOARD (BoardSize){30, 30}
#define LARGE_BOARD (BoardSize){70, 70}

#endif

