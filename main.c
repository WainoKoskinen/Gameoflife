/**
 * @file main.c
 * @brief Ohjelman käynnistys ja pääsilmukka.
 * @author e2402230
 * @version 1.0
 * @date 2025-11-26
 *
 * @details Tämä tiedosto sisältää main()-funktion, joka alustaa
 * ncurses-kirjaston ja hallitsee siirtymiä valikoiden (Menu),
 * asetusten (Settings) ja itse pelin (Game) välillä.
 */

#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"
#include <string.h>


int menu(void);
int GameSettings(void);
int NewGame(void);
int fileMenu(void);

//globaalit muuttujat
/** * @brief Pelin maksimikierrosmäärä. 
 * @note Tätä muokataan askRounds()-funktiossa ja luetaan pelisilmukassa.
 */
int maxGenerations = 0;
/** @brief Valittu pelilaudan koko (rivit ja sarakkeet). */
BoardSize selected_board;
/** @brief Valittu pelimoodi (Normal, Fast, Both). */
GameMode selected_mode;
/** @brief Valittu biomi (Snow, Forest). */
Biome selected_biome;


/**
 * @brief Pääohjelma.
 * * Alustaa ncurses-näytön ja pyörittää while-silmukkaa, jossa
 * käyttäjä navigoi valikoissa. Ohjelma päättyy, kun menu()-funktio
 * palauttaa lopetuskomennon.
 * * @return int 0, kun ohjelma suoritetaan onnistuneesti.
 */
int main() {
    initscr();
     cbreak();
    noecho();
     keypad(stdscr, TRUE);
/*
     if (has_colors()) {
        start_color();
        // Alustetaan kaikki pelin käyttämät värit 
        init_pair(1, COLOR_BLUE, COLOR_BLACK);  // Normaali solu
        init_pair(2, COLOR_BLACK, COLOR_WHITE); // Tyhjä solu (Snow)
        init_pair(3, COLOR_RED, COLOR_RED);     // Nopea solu
        init_pair(4, COLOR_BLACK, COLOR_GREEN); // Tyhjä solu (Forest)
    }

*/
     while (1){
        clear();  
        refresh();
      int valinta = menu();   
        if (valinta == 1) break; //quit

        int settings = GameSettings(); 
        if (settings == -1) continue; 

        //jos käyttäjä valitsee file menun. mennään tätä
        if (settings == 1) { //file menuun
            int pattern = fileMenu();   
            if (pattern == -1) continue;  //file valikon valinta

            maxGenerations = askRounds();
            if (maxGenerations <= 0) continue;  //jos antaa ei numeroita palaa takaisin 

            
            selected_board = LARGE_BOARD; 
            selected_mode = NORMAL_MODE;
            selected_biome = BIOME_FOREST;

            cell board[selected_board.rows][selected_board.cols];
            memset(board, 0, sizeof(cell) * selected_board.rows * selected_board.cols);

            
            if (pattern == Blinker) 
            {
                loadPattern("Bllinker.txt", selected_board.rows, selected_board.cols, board); //blinker
            }
            else if(pattern == Glider)
            {
                loadPattern("Glider.txt", selected_board.rows, selected_board.cols, board); //glider
            } else if(pattern == SavedGame){

                loadConfig("config.txt");
                if (loadPattern("last_game.txt", selected_board.rows, selected_board.cols, board) == 0)
                {
           clear();
                    // Ilmoitetaan käyttäjälle jos tallennusta ei löytynyt
                
                    mvprintw(LINES/2, (COLS-40)/2, "ERROR");
                    mvprintw(LINES/2 + 1, (COLS-40)/2, "press anything to continue");
                   
                    getch();
                    continue;
            }}
            
            start_game(selected_board, selected_mode, selected_biome, board);
           if(HandleEndGame(selected_board.rows, selected_board.cols, board)==1){
            break;
           }
        } 
      
    
        //jos käyttäjä valitsee new gamen menusta mennään tätä tietä

        else {       //new game valinta menusta
            int start_valinta = NewGame(); 
            if (start_valinta == -1 || start_valinta != 3) continue;

            maxGenerations = askRounds();
            if (maxGenerations <= 0) continue; //jos antaa ei numeroita palaa takaisin

            cell board[selected_board.rows][selected_board.cols];
            memset(board, 0, sizeof(cell) * selected_board.rows * selected_board.cols);

            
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
            } else {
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
            HandleEndGame(selected_board.rows, selected_board.cols, board);
        }
    }
             // Käyttäjä ei painanut "Start", joten lopetetaan
             endwin();
             return 0;
        }
 
