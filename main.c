#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"
#include <string.h>


int menu(void);
int GameSettings(void);
int NewGame(void);
int fileMenu(void);


int maxGenerations = 0;
BoardSize selected_board;
GameMode selected_mode;
Biome selected_biome;

int main() {
    initscr();
     cbreak();
    noecho();
     keypad(stdscr, TRUE);

      int valinta = menu();   // menu: Play tai Quit
    if (valinta == 1) {
       endwin();
        return 0;
    }

    int settings = GameSettings(); //New game / file

  if (settings == 1) {
        int pattern = fileMenu();   // 0  Blinker, 1  Glider

        clear();
        printw("How many rounds?\n");
        refresh();
        echo();
        scanw("%d", &maxGenerations);
        noecho(); 
        // luodaan oletusasetukset jos tullaan file valikosta
        selected_board = SMALL_BOARD;
        selected_mode = NORMAL_MODE;
        selected_biome = BIOME_FOREST;

      cell board[selected_board.rows][selected_board.cols];

       if (pattern == Blinker) // TAI (pattern == 1)
{
    loadPattern("Bllinker.txt", selected_board.rows, selected_board.cols, board);
}
else // Tämä on Glider (pattern == 2)
{
    loadPattern("Glider.txt", selected_board.rows, selected_board.cols, board);
}
    
      start_game(selected_board, selected_mode, selected_biome, board);
      
      
    } else {
       
        
        // 1. KUTSU NewGame()-valikko
        int start_valinta = NewGame(); 
        
        // NewGame palauttaa 3 jos painetaan "Start"
        if (start_valinta != 3) {
             // Käyttäjä ei painanut "Start", joten lopetetaan
             endwin();
             return 0;
        }}
 
clear();
   printw("How many rounds\n");
   refresh();
    echo();
   scanw("%d", &maxGenerations );
   noecho();
   cell board[selected_board.rows][selected_board.cols];
   memset(board, 0, sizeof(board));

   
   if (selected_mode == FAST_MODE) {
        board[3][4].current = 2;
        board[4][3].current = 2;
        board[4][4].current = 2;
        board[4][5].current = 2;
        board[5][5].current = 2;
    } else if(selected_mode == NORMAL_MODE) {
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
 
   start_game(selected_board, selected_mode, selected_biome, board);

getch();
        endwin(); 
    return 0;
  
}