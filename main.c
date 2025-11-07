#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"


int menu(void);
int GameSettings(void);
int NewGame(void);
int fileMenu(void);
int loadPattern(const char *filename, cell board[25][30]); 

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
        scanw("%d", &maxGenerations);

        // luodaan oletusasetukset jos tullaan file valikosta
        selected_board = LARGE_BOARD;
        selected_mode = NORMAL_MODE;
        selected_biome = BIOME_SNOW;

        // alustetaan pelilauta
        cell board[25][30] = {0};

        if (pattern == 0)
            loadPattern("blinker.txt", board);
        else
            loadPattern("glider.txt", board);

        start_game(selected_board, selected_mode, selected_biome);
        endwin();
        return 0;
    }
    if (NewGame() != 3) {  
        endwin();
        return 0;
    }
 
clear();
   printw("How many rounds\n");
   refresh();

   scanw("%d", &maxGenerations );
 
   start_game(selected_board, selected_mode, selected_biome);


        endwin(); 
    return 0;
    
}