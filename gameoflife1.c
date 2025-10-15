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

int CountLiveNeighbors(int rows, int cols, struct cell board[rows][cols], int row, int col);
int HasLiveCells(int rows, int cols, struct cell board[rows][cols]);

void start_game(BoardSize size)
{
    struct cell board[size.rows][size.cols];

    memset(board, 0, sizeof(board)); //tällä taulukon nollaus
board[3][4].current = 1;
    board[4][3].current = 1;
    board[4][4].current = 1;
    board[4][5].current = 1;
    board[5][5].current = 1;

    board[10][10].current = 1;
board[11][10].current = 1;
  board[10][11].current = 1;
  board[11][11].current = 1;
  board[11][12].current = 1;

    initscr();
start_color();
init_pair(1, COLOR_BLUE, COLOR_BLUE);
init_pair(2, COLOR_BLACK, COLOR_WHITE);

     int generation = 1;
    int maxGenerations;
     cbreak();        // Sallii syötteen ilman Enter-puskurointia
    echo();
    printw("How many rounds\n");
    refresh(); 
  
    scanw("%d", &maxGenerations );
    refresh();
    getch(); 
    while (HasLiveCells(size.rows, size.cols, board) && generation <= maxGenerations) {
        // Laske future
        for (int row = 0; row < size.rows; row++)
            for (int column = 0; column < size.cols; column++) {
                int LiveNeighbors = CountLiveNeighbors(size.rows, size.cols, board, row, column);
                if (board[row][column].current == 1)
                    board[row][column].future = (LiveNeighbors < 2 || LiveNeighbors > 3) ? 0 : 1;
                else
                    board[row][column].future = (LiveNeighbors == 3) ? 1 : 0;
            }

        // Kopioi future → current
        for (int row = 0; row < size.rows; row++)
            for (int column = 0; column < size.cols; column++)
                board[row][column].current = board[row][column].future;

                clear();
        
        
      for (int row = 0; row < size.rows; row++) {
            move(row + 1, 0);
            for (int column = 0; column < size.cols; column++) {
                if (board[row][column].current == 1) {
                    attron(COLOR_PAIR(1));  // blue background
                    printw("  ");           // print two spaces for a “cell”
                    attroff(COLOR_PAIR(1));
                } else {
                    attron(COLOR_PAIR(2));  // white background
                    printw("  ");
                    attroff(COLOR_PAIR(2));
                }
            }
        }
        generation++;
        refresh();
        napms(1000);  //ajastin nopeudesta
    }

    
    getch();
    endwin(); 
}




// funktio, jolla katsotaan elävän solun naaurit
int CountLiveNeighbors(int rows, int cols, struct cell board[rows][cols], int row, int col)
{
  int sum = 0;
  int rowi, columni;

  for (rowi = -1; rowi <= 1; rowi++)
  { // looppaa kaikki 8 naapuria sen takia (-1)-1
    for (columni = -1; columni <= 1; columni++)
    {
      if (rowi == 0 && columni == 0)
        continue;

      int neighborRow = row + rowi;
      int neighborCol = col + columni;
      if (neighborRow >= 0 && neighborRow < rows && neighborCol >= 0 && neighborCol < cols)
      {
        sum += board[neighborRow][neighborCol].current;
      }
    }
  }

  return sum;
}

// tarkistaa onko laudalla eläviä soluja
int HasLiveCells(int rows, int cols, struct cell board[rows][cols])
{
  for (int row = 0; row < rows; row++)
    for (int col = 0; col < cols; col++)
      if (board[row][col].current == 1)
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