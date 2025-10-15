#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"

// prototyypit molemmista tiedostoista
int menu();
void start_game();
int menu();
int GameSettings();
int NewGame();
int fileMenu();
BoardSize Boardsize();
void start_game(BoardSize size);
int maxGenerations;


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
   BoardSize size = Boardsize(); //tallennetaan käyttäjän koko
  cbreak();           // Sallii syötteen ilman Enter-puskurointia
echo(); 
   printw("How many rounds\n");
   refresh();

   scanw("%d", &maxGenerations );
   getch();
   refresh();
    start_game(size);
    
    return 0;
    endwin(); 
}