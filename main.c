/**
 * @file main.c
 * @brief Program entry point and main loop.
 * @author e2402230
 * @version 1.1
 * @date 2025-11-26
 *
 * @details This file contains the main() function which initializes
 * ncurses and handles transitions between Menu, Settings, and Game.
 */

#include <ncurses.h>
#include <stdio.h>
#include "Boardsize.h"
#include <string.h>


int menu(void);
int GameSettings(void);
int NewGame(void);
int fileMenu(void);

// Global variables
/** * @brief Maximum number of generations. 
 * @note Edited by askRounds() and read in the game loop.
 */
int maxGenerations = 0;
/** @brief Selected board size (rows and cols). */
BoardSize selected_board;
/** @brief Selected game mode (Normal, Fast, Both). */
GameMode selected_mode;
/** @brief Selected biome (Snow, Forest, Both). */
Biome selected_biome;


/**
 * @brief Main program.
 * * Initializes ncurses and runs the while-loop where the user
 * navigates menus. Ends when menu() returns quit command.
 * * @return int 0 on success.
 */
int main() {
    initscr();
     cbreak();
    noecho();
     keypad(stdscr, TRUE);

     while (1){
        clear();  
        refresh();
      int valinta = menu();   
        if (valinta == 1) break; // quit

        int settings = GameSettings(); 
        if (settings == -1) continue; 

    
        // CASE A: LOAD FROM FILE
        if (settings == 1) { // file menu
            int pattern = fileMenu();   
            if (pattern == -1) continue;  

            maxGenerations = askRounds();
            if (maxGenerations <= 0) continue; 

           
            selected_board = LARGE_BOARD; 
            selected_mode = NORMAL_MODE;
            selected_biome = BIOME_FOREST;

            cell board[selected_board.rows][selected_board.cols];
            memset(board, 0, sizeof(cell) * selected_board.rows * selected_board.cols);

            
            if (pattern == Blinker) 
            {
                loadPattern("Blinker.txt", selected_board.rows, selected_board.cols, board); 
            }
            else if(pattern == Glider)
            {
                loadPattern("Glider.txt", selected_board.rows, selected_board.cols, board); 
            } else if(pattern == SavedGame){

                loadConfig("config.txt");
                if (loadPattern("last_game.txt", selected_board.rows, selected_board.cols, board) == 0)
                {
                    clear();
                    mvprintw(LINES/2, (COLS-40)/2, "ERROR: Could not load saved game.");
                    mvprintw(LINES/2 + 1, (COLS-40)/2, "press anything to continue");
                    getch();
                    continue;
                }
            }
            
            start_game(selected_board, selected_mode, selected_biome, board);
            if(HandleEndGame(selected_board.rows, selected_board.cols, board)==1){
                break;
            }
        } 
      
    
       
        // CASE B: NEW GAME 
       
        else {       
            int start_valinta = NewGame(); 
            if (start_valinta == -1 || start_valinta != 3) continue;

            maxGenerations = askRounds();
            if (maxGenerations <= 0) continue; 

            cell board[selected_board.rows][selected_board.cols];
            memset(board, 0, sizeof(cell) * selected_board.rows * selected_board.cols);

            if (selected_mode == FAST_MODE) {
                // Red 
                board[3][4].current = 2;
                board[4][3].current = 2;
                board[4][4].current = 2;
                board[4][5].current = 2;
                board[5][5].current = 2;
            } else if(selected_mode == NORMAL_MODE) {
                // Blue 
                board[3][4].current = 1; 
                board[4][3].current = 1;
                board[4][4].current = 1;
                board[4][5].current = 1;
                board[5][5].current = 1;
            } else {
                // Mixed 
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

            //  RIGHT SIDE INITIALIZATION (Only if Large Board)
            
           if (selected_board.cols > 30) 
            {
              
                if (selected_mode == NORMAL_MODE || selected_mode == BOTH_MODE) {
                    
                    board[12][36].current = 1;
                    board[13][37].current = 1;
                    board[14][35].current = 1;
                    board[14][36].current = 1;
                    board[14][37].current = 1;
                }

               
                if (selected_mode == FAST_MODE || selected_mode == BOTH_MODE) {
                
                    board[15][17].current = 2;
                    board[16][18].current = 2;
                    board[17][16].current = 2;
                    board[17][17].current = 2;
                    board[17][18].current = 2;

                    board[25][35].current = 2;
                    board[25][36].current = 2;
                    board[25][37].current = 2;
                }
            }
        
            start_game(selected_board, selected_mode, selected_biome, board);
            
            if (HandleEndGame(selected_board.rows, selected_board.cols, board) == 1) {
                break;
            }
        }
    }
    
    // User didn't press Start, or quit
    endwin();
    return 0;
}