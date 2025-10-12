
#include <stdio.h>

// prototyypit molemmista tiedostoista
int menu();
void start_game();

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

    int NewGameSettings = NewGame();

    if(NewGameSettings == 0){
        BiomeMenu();
    } else if(NewGameSettings == 1){
        PopulationMenu();
    } else if(NewGameSettings == 2) {
        Boardsize();
        
    } else{
        //tähän starttti!
    }

    start_game();

    
    return 0;
}