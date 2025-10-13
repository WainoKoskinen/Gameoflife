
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


int main() {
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
    start_game(size);
    
    return 0;
}