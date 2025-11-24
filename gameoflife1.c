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

/*tämän tiedoston sisäiset funktiot */
int CountFastNeighbors(int rows, int cols,  cell board[rows][cols], int row, int col);
int CountLiveNeighbors(int rows, int cols,  cell board[rows][cols], int row, int col);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);


//pääfunktio
/**
 * @brief Käynnistää Game of Life -pääsilmukan.
 * * Tämä funktio hoitaa pelin piirtämisen, logiikan laskemisen ja
 * kierrosten hallinnan.
 * * @param size Pelilaudan koko (BoardSize struct).
 * @param mode Pelimoodi (NORMAL_MODE, FAST_MODE, BOTH_MODE).
 * @param biome Valittu biomi (BIOME_SNOW, BIOME_FOREST).
 * @param board Osoitin pelilautataulukkoon.
 * @return void
 */
void start_game(BoardSize size, GameMode mode, Biome biome, cell board[size.rows][size.cols])
{

    //väriasetukset
    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLUE);   // normaali solu
    init_pair(3, COLOR_RED, COLOR_RED);     // nopea solu

    if (biome == BIOME_SNOW){ // Snow
    init_pair(2, COLOR_BLACK, COLOR_WHITE);} // tyhjä solu
    else{ // Forest
    init_pair(2, COLOR_BLACK, COLOR_GREEN);} // tyhjä solu

    
    
    int generation = 1;



    //pääsilmukka. jatkuu niin kauan kuin kierroksia on
    while ((HasLiveCells(size.rows, size.cols, board) || HasFastLiveCells(size.rows, size.cols, board))
           && generation <= maxGenerations)
    {
       
        // Käy läpi vain aktiivisen pelialueen, eli "muurien" sisäpuoli.
for (int row = 1; row < size.rows -1; row++)
{
    for (int column = 1; column < size.cols -1; column++)
    {
        // Lasketaan naapurit KULLEKIN solulle
        int liveNeighbors = CountLiveNeighbors(size.rows, size.cols, board, row, column);
        int fastNeighbors = CountFastNeighbors(size.rows, size.cols, board, row, column);

        // Päätetään solun future sen current tilan perusteella
      switch(board[row][column].current) {
            case 1: // normaali solu säännöt
                if (biome == BIOME_SNOW) {
                    // Snow Selviytyy vain tasan 3 naapurilla
                    if(liveNeighbors != 3)
                        board[row][column].future = 0; 
                    else
                        board[row][column].future = 1; 
                } else {
                    // NORMAALI forest Selviytyy 2 tai 3 naapurilla
                    if(liveNeighbors < 2 || liveNeighbors > 3)
                        board[row][column].future = 0; 
                    else
                        board[row][column].future = 1;
                        
                }
                break;

            case 2: // nopea solu säännöt
                if (biome == BIOME_SNOW) {
                    // Snow Selviytyy 2 tai 3 nopealla naapurilla
                    if(fastNeighbors < 2 || fastNeighbors > 3)
                        board[row][column].future = 0; 
                    else
                        board[row][column].future = 2; 
                } else {
                    // NORMAALI forest Selviytyy 1-4 nopealla naapurilla
                    if(fastNeighbors < 1 || fastNeighbors > 4)
                        board[row][column].future = 0; 
                    else
                        board[row][column].future = 2; 
                }
                break;

            case 0: // tyhjä solu säännöt
            if (mode == NORMAL_MODE) 
            {
                // NORMAL-tilassa vain sinisiä voi syntyä
                if (liveNeighbors == 3)
                    board[row][column].future = 1;
                else
                    board[row][column].future = 0;
            } 
            else if (mode == FAST_MODE) 
            {
                // FAST-tilassa vain punaisia voi syntyä
                if (fastNeighbors == 3)
                    board[row][column].future = 2;
                else
                    board[row][column].future = 0;
            }
            else //  BOTH MODE
            {
                // Molemmat tyypit voivat syntyä
                if(liveNeighbors == 3)
                    board[row][column].future = 1;
                else if(fastNeighbors == 3)
                    board[row][column].future = 2;
                else
                    board[row][column].future = 0;
            }
            break;
    
         }
      }
 }

        //laskenta silmukka
        // Kopioi futuresta current
        // Tämä silmukka käy läpi koko laudan (myös muurit) jotta muurit pysyvät nollana.
        for (int row = 0; row < size.rows; row++)
        {
            for (int column = 0; column < size.cols; column++)
            {
                board[row][column].current = board[row][column].future;
            }
        }

        clear();
        //piirto silmukka
        // Piirretään pelilauta (riviltä 1 alkaen)
        for (int row = 0; row < size.rows; row++)
        {
            move(row + 1, 0);
            for (int column = 0; column < size.cols; column++)
            {
                if (board[row][column].current == 1)
                {
                    // Piirrä normaali solu (sininen)
                    attron(COLOR_PAIR(1));
                    printw("  ");// Kaksi välilyöntiä tekee solusta neliön
                    attroff(COLOR_PAIR(1));
                }
                else if (board[row][column].current == 2)
                {
                    // Piirrä nopea solu (punainen)
                    attron(COLOR_PAIR(3));
                    printw("  ");
                    attroff(COLOR_PAIR(3));
                }
                else
                {
                    // Piirrä tyhjä solu (taustaväri)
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


    
}





// funktio, jolla katsotaan elävän solun naaurit
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col) {
  // Reunasoluilla ei ole naapureita
    int sum = 0; // laskee kaikkien elävien solujen määrän (1 tai 2)
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < rows && c >= 0 && c < cols) {
                if (board[r][c].current == 1)
                    sum++; // kaikki elävät solut lasketaan 1
            }
        }
    }
    return sum;
}
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col) {
      // Reunasoluilla ei ole naapureita
  

    int sum = 0;
    for(int i=-1;i<=1;i++){
        for(int j=-1;j<=1;j++){
            if(i==0 && j==0) continue;
            int r = row+i, c = col+j;
            if(r>=0 && r<rows && c>=0 && c<cols){
                if(board[r][c].current==2)
                 sum++;
            }
        }
    }
    return sum;
}


// tarkistaa onko laudalla eläviä soluja
int HasLiveCells(int rows, int cols, cell board[rows][cols])
{
  for (int row = 1; row < rows - 1; row++)
    for (int col = 1; col < cols - 1; col++)
      if (board[row][col].current == 1)
        return 1;
  return 0;
}

int HasFastLiveCells(int rows, int cols,cell board[rows][cols])
{
  for (int row = 1; row < rows - 1; row++)
    for (int col = 1; col < cols - 1; col++)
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