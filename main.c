
#include <stdio.h>

// prototyypit molemmista tiedostoista
int menu();
void start_game();

int main() {
      int valinta = menu();   // menu: Play tai Quit
    if (valinta == 1) {
        printf("Ohjelma suljetaan.\n");
        return 0;
    }

    int settings = GameSettings(); //biome asetus
 
    if (settings ==0){
        Biome();
       
    }else if(settings ==1 ){
        Population();
       
    }else{
        file();
    }

    easygame_start();

    
    return 0;
}