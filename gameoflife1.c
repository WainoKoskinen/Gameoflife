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
#include <string.h>

/* Definitions and Constants */
#define COLUMNS 9

struct cell
{
  int current; /* current situation, which is visible on screen */
  int future;  /* temporary calculation area for next round calculation */
};

// funktio, jolla katsotaan elävän solun naaurit
int CountLiveNeighbors(struct cell board[9][9], int row, int column)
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
      int neighborCol = column + columni;
      if (neighborRow >= 0 && neighborRow < 9 && neighborCol >= 0 && neighborCol < 9)
      {
        sum += board[neighborRow][neighborCol].current;
      }
    }
  }

  return sum;
}

// tarkistaa onko laudalla eläviä soluja
int HasLiveCells(struct cell board[9][9])
{
  for (int row = 0; row < 9; row++)
    for (int col = 0; col < 9; col++)
      if (board[row][col].current == 1)
        return 1;
  return 0;
}

int main()
{

  struct cell board[9][9] = {0}; // boardi

  int boardB, boardA, row, column;

  // pelin valitseminen
  printf("Choose Your Game Of Life\n");
  printf("1. Blinker\n");
  printf("2. Glider\n");
  int peli;
  scanf("%d", &peli);

  char filename[100] = {0};
  if (peli == 1)
  {
    strcpy(filename, "Blinker.txt");
  }
  else if (peli == 2)
  {
    strcpy(filename, "Glider.txt");
  }
  else
  {
    printf("Try again!\n");
    return 1;
  }

  FILE *fp = fopen(filename, "r");
  if (fp == NULL)
  {
    printf("Can't open file: %s\n", filename);
    return 1;
  }

  int r = 0, c = 0;
  char state_c;

  while (fscanf(fp, "%c", &state_c) == 1 && r < 9)
  {
    if (state_c >= '0' && state_c <= '1')
    { // hyväksyy vain 0 ja 1
      board[r][c].current = state_c - '0';
      c++;
      if (c >= COLUMNS)
      {
        c = 0;
        r++;
      }
    }
  }
  fclose(fp);

  /*
    for (boardA = 0; boardA < 9; boardA++)
    { // looppaa kaksi boardia ja antaa 0 jokaiseen
      for (boardB = 0; boardB < 9; boardB++)
      {
        board[boardA][boardB].current = 0;
      }
    }

    board[4][3].current = 1;
  board[4][4].current = 1;
  board[4][5].current = 1;

  */

  int generation = 1;
  int maxGenerations = 3; // max generaatio niin ei ole ikuinen loop
  while (HasLiveCells(board) && generation <= maxGenerations)
  {
    //  Laske future kaikille
    for (row = 0; row < 9; row++)
    {
      for (column = 0; column < 9; column++)
      {
        int LiveNeighbors = CountLiveNeighbors(board, row, column);
        if (board[row][column].current == 1)
        {
          if (LiveNeighbors < 2 || LiveNeighbors > 3)
            board[row][column].future = 0;
          else
            board[row][column].future = 1;
        }
        else
        {
          if (LiveNeighbors == 3)
            board[row][column].future = 1;
          else
            board[row][column].future = 0;
        }
      }
    }

    // 2 Kopioi future → current
    for (row = 0; row < 9; row++)
      for (column = 0; column < 9; column++)
        board[row][column].current = board[row][column].future;

    // 3 Tulosta current
    printf("Generation %d:\n", generation++);
    for (row = 0; row < 9; row++)
    {
      for (column = 0; column < 9; column++)
        printf("%d ", board[row][column].current);
      printf("\n");
    }
    printf("\n");
  }
  printf("Press Enter to exit...");
  getchar();
  getchar();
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