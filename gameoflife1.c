/**
 * file:    gameoflife1.c
 * author:  e2402230
 * date:    21.09.2025
 * version: 1.0
 *
 * brief: Game of lifen säännöt
Each cell with one or no neighbours' dies, as if by loneliness.
Each cell with four or more neighbours dies, as if by overpopulation.
Each cell with two or three neighbours survives.
Each cell with three neighbours becomes populated.
 *
 *
 *
 * This software is released under the GPL License.
 */

/* Includes */
#include <stdio.h>
#include <ncurses.h>
#include "Boardsize.h"
#include <string.h>

struct cell
{
  int current; /* current situation, which is visible on screen */
  int future;  /* temporary calculation area for next round calculation */
};
int CountFastNeighbors(int rows, int cols,  cell board[rows][cols], int row, int col);
int CountLiveNeighbors(int rows, int cols,  cell board[rows][cols], int row, int col);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);


void start_game(BoardSize size, GameMode mode, Biome biome)
{
     cell board[size.rows][size.cols];

    // Taulukon nollaus
    memset(board, 0, sizeof(board));

    //alku board
    if (mode == FAST_MODE) {
        board[3][4].current = 2;
        board[4][3].current = 2;
        board[4][4].current = 2;
        board[4][5].current = 2;
        board[5][5].current = 2;
    } else if(mode == NORMAL_MODE) {
        board[3][4].current = 1;
        board[4][3].current = 1;
        board[4][4].current = 1;
        board[4][5].current = 1;
        board[5][5].current = 1;
    } else{
board[3][4].current = 2;
        board[4][3].current = 2;
        board[4][4].current = 2;
        board[4][5].current = 2;
        board[5][5].current = 2;
  board[9][9].current = 1;
        board[9][10].current = 1;
        board[10][10].current = 1;
        board[10][11].current = 1;
        board[11][10].current = 1;
    }


    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLUE);   // normaali solu
    init_pair(3, COLOR_RED, COLOR_RED);     // nopea solu

    if (biome == BIOME_SNOW){ // Snow
    init_pair(2, COLOR_BLACK, COLOR_WHITE);} // tyhjä solu
    else{ // Forest
    init_pair(2, COLOR_BLACK, COLOR_GREEN);} // tyhjä solu


    int generation = 1;

    while ((HasLiveCells(size.rows, size.cols, board) || HasFastLiveCells(size.rows, size.cols, board))
           && generation <= maxGenerations)
    {
       
        // Laske future
for (int row = 0; row < size.rows; row++)
{
    for (int column = 0; column < size.cols; column++)
    {
        int liveNeighbors = CountLiveNeighbors(size.rows, size.cols, board, row, column);
        int fastNeighbors = CountFastNeighbors(size.rows, size.cols, board, row, column);

        switch(board[row][column].current) {
            case 1: // normaali solu
                if(liveNeighbors < 2 || liveNeighbors > 3)
                    board[row][column].future = 0; // kuolee
                else
                    board[row][column].future = 1; // selviytyy
                break;

            case 2: // nopea solu
                if(liveNeighbors < 1 || liveNeighbors > 4)
                    board[row][column].future = 0; // kuolee
                else
                    board[row][column].future = 2; // selviytyy
                break;

            case 0: // tyhjä solu
                if(liveNeighbors == 3 && fastNeighbors == 0)
                    board[row][column].future = 1; // syntyy normaali solu
                else if(fastNeighbors >= 1 && (liveNeighbors == 2 || liveNeighbors == 3))
                    board[row][column].future = 2; // syntyy nopea solu
                else
                    board[row][column].future = 0; // pysyy tyhjänä
                break;
        }
    }
}


        // Kopioi futuresta current
        for (int row = 0; row < size.rows; row++)
        {
            for (int column = 0; column < size.cols; column++)
            {
                board[row][column].current = board[row][column].future;
            }
        }

        clear();

        
        for (int row = 0; row < size.rows; row++)
        {
            move(row + 1, 0);
            for (int column = 0; column < size.cols; column++)
            {
                if (board[row][column].current == 1)
                {
                    attron(COLOR_PAIR(1));
                    printw("  ");
                    attroff(COLOR_PAIR(1));
                }
                else if (board[row][column].current == 2)
                {
                    attron(COLOR_PAIR(3));
                    printw("  ");
                    attroff(COLOR_PAIR(3));
                }
                else
                {
                    attron(COLOR_PAIR(2));
                    printw("  ");
                    attroff(COLOR_PAIR(2));
                }
            }
        }

        generation++;
        refresh();
        napms(1000); 
    }

    getch();
    
}





// funktio, jolla katsotaan elävän solun naaurit
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col) {
    int sum = 0; // laskee kaikkien elävien solujen määrän (1 tai 2)
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < rows && c >= 0 && c < cols) {
                if (board[r][c].current > 0)
                    sum++; // kaikki elävät solut lasketaan 1
            }
        }
    }
    return sum;
}
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col) {
    int sum = 0;
    for(int i=-1;i<=1;i++){
        for(int j=-1;j<=1;j++){
            if(i==0 && j==0) continue;
            int r = row+i, c = col+j;
            if(r>=0 && r<rows && c>=0 && c<cols){
                if(board[r][c].current==2) sum++;
            }
        }
    }
    return sum;
}


// tarkistaa onko laudalla eläviä soluja
int HasLiveCells(int rows, int cols, cell board[rows][cols])
{
  for (int row = 0; row < rows; row++)
    for (int col = 0; col < cols; col++)
      if (board[row][col].current == 1)
        return 1;
  return 0;
}

int HasFastLiveCells(int rows, int cols,cell board[rows][cols])
{
  for (int row = 0; row < rows; row++)
    for (int col = 0; col < cols; col++)
      if (board[row][col].current == 2)
        return 1;
  return 0;
}





/**
 * brief: License Information
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */