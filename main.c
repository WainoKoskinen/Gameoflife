#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"

// prototyypit molemmista tiedostoista
int menu();



int GameSettings();
int NewGame();
int fileMenu();

int maxGenerations;
GameMode PopulationMenu();

int main() {
    initscr();
      int valinta = menu();   // menu: Play tai Quit
    if (valinta == 1) {
        return 0;
    }

    int settings = GameSettings(); //New game / file
 
    if (settings == 0){
        NewGame();
       
    }else{
        fileMenu();
    }

  /*  int NewGameSettings = NewGame();

    if(NewGameSettings == 0){
        BiomeMenu();
    } else if(NewGameSettings == 1){
        PopulationMenu();
    } else if(NewGameSettings == 2){
        Boardsize();
    } else{
        return 0;
    } */

    int New = NewGame();
   BoardSize size = Boardsize(); 
    GameMode mode = PopulationMenu();
  cbreak();          
echo(); 
 int choi;
 /*GameMode mode;
    printw("Valitse pelin tila:\n");
    printw("1 - Normaali eliö\n");
    printw("2 - Nopea eliö\n");
     printw("3 - molemmat\n");
    printw("Valintasi: ");
    refresh();
    scanw("%d", &choi);
    refresh();

    
if (choi == 2) {
    mode = FAST_MODE;
} else if (choi == 3) {
    mode = BOTH_MODE;
} else {
    mode = NORMAL_MODE;
} */

   printw("How many rounds\n");
   refresh();

   scanw("%d", &maxGenerations );
 
   start_game(size, mode);


        endwin(); 
    return 0;
    
}