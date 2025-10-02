
#include <stdio.h>

// prototyypit molemmista tiedostoista
int menu();
void start_game();

int main() {
    int valinta = menu();
    if (valinta == 0) {
        GameSettings();
        start_game();
    } else {
        printf("Ohjelma suljetaan.\n");
    }
    return 0;
}