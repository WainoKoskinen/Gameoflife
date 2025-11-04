#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"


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
 
    if (settings == 1){
        fileMenu();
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