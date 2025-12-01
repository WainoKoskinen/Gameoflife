/**
 * @file menuu.c
 * @brief Implementation of UI, menus, and file handling.
 * @author e2402230
 * @date 2025-11-26

 * @details This file contains all ncurses-based menus, user input reading,
 * and game state saving/loading functionality.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "Boardsize.h"
#include <string.h>

/**
 * @brief Displays the main menu (Play / Quit).
 * * Creates an ncurses window where the user can select 
 * to play or quit using arrow keys.
 * * @return int 0 if "Play", 1 if "Quit".
 */
int menu(void)
{
    cbreak();
    noecho();

    int height = 15;
    int width = 30;

    int starty = (LINES - height) / 2;
    int startx = (COLS - width) / 2;

    WINDOW *win = newwin(height, width, starty, startx);
    box(win, 0, 0);
    keypad(win, TRUE); // allow arrow keys

    char *choices[2] = {
        "Play",
        "Quit",
    };
    int choice;
    int highlight = 0;

    while (1)
    {
        werase(win);
        box(win, 0, 0);

        // gameoflife text
        wattron(win, A_BOLD | A_UNDERLINE);      
        mvwprintw(win, 1, 9, "Game of Life");    
        wattroff(win, A_BOLD | A_UNDERLINE);

        for (int i = 0; i < 2; i++)
        {
            if (i == highlight)
                wattron(win, A_REVERSE);
            mvwprintw(win, i + 3, 1, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }
        wrefresh(win);

        choice = wgetch(win);
        switch (choice)
        {
        case KEY_UP:
            highlight = (highlight + 1) % 2;
            break;
        case KEY_DOWN:
            highlight = (highlight + 1) % 2;
            break;
        case 10: // Enter
            return highlight; // 0 = Play, 1 = Quit
        }
    }
}

/**
 * @brief Menu for game mode selection (New Game / Files).
 * * @return int 0 for "New Game", 1 for "Files" (load saved).
 */
int GameSettings(void)
{
    cbreak();
    noecho();

    int height = 15;
    int width = 30;
    int starty = (LINES - height) / 2;
    int startx = (COLS - width) / 2;

    WINDOW *win = newwin(height, width, starty, startx);
    
    box(win, 0, 0);
    keypad(win, TRUE); // allow arrow keys

    char *choices[2] = {
        "New Game",
        "Files"};
    int choice;
    int highlight = 0;

    while (1)
    {
        werase(win);
        box(win, 0, 0);

          // gameoflife text
        wattron(win, A_BOLD | A_UNDERLINE);      
        mvwprintw(win, 1, 9, "Game of Life");    
        wattroff(win, A_BOLD | A_UNDERLINE);

        for (int i = 0; i < 2; i++)
        {
            if (i == highlight)
              {wattron(win, A_REVERSE);}
            mvwprintw(win, i + 3, 1, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }
        wrefresh(win);

        choice = wgetch(win);
        switch (choice)
        {
        case KEY_UP:
            highlight = (highlight + 1) % 2;
            break;
        case KEY_DOWN:
            highlight = (highlight + 1) % 2;
            break;
        case 10: // Enter
            return highlight;
        }
    }
}
   
/**
 * @brief Configuration menu for new game settings.
 * * User can adjust Biome, Population, and Board size here
 * before starting the game ("Start").
 * * @return int Returns 3 when "Start" is selected.
 */
int NewGame()
{
    initscr();
    cbreak();
    noecho();

    int height = 15;
    int width = 30;

    int starty = (LINES - height) / 2;
    int startx = (COLS - width) / 2;

    WINDOW *win = newwin(height, width, starty, startx);
    box(win, 0, 0);
    keypad(win, TRUE); // allow arrow keys
     wrefresh(win);

    char *choices[4] = {
        "Biome",
        "Population",
        "Board",
        "Start",
    };
    int choice;
    int highlight = 0;

    while (1)
    {
        werase(win);
        box(win, 0, 0);

           // gameoflife text
        wattron(win, A_BOLD | A_UNDERLINE);      
        mvwprintw(win, 1, 9, "Game of Life");    
        wattroff(win, A_BOLD | A_UNDERLINE);

        for (int i = 0; i < 4; i++)
        {
            if (i == highlight)
                wattron(win, A_REVERSE);
            mvwprintw(win, i + 3, 1, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }
        wrefresh(win);

        choice = wgetch(win);
      switch (choice) {
            case KEY_UP:
                highlight--;
                if (highlight < 0) highlight = 3;
                break;
            case KEY_DOWN:
                highlight++;
                if (highlight > 3) highlight = 0;
                break;
                
            case 10: // Enter
                if (highlight == 0)
                    selected_biome = BiomeMenu();
                else if (highlight == 1)
                    selected_mode = PopulationMenu();
                else if(highlight == 2)
                selected_board = Boardsize();
                     else if (highlight == 3)
                {
                    delwin(win);
                
                    touchwin(stdscr);
                refresh();
                    return 3; // Start game
                }
                break;
        }
    }
}


/**
 * @brief Menu for biome selection (Snow / Forest / Both).
 * @return Biome Selected biome enum.
 */
Biome BiomeMenu(void) {
    int highlight = 0;
    int c;

    
    char *options[3] = { "Snow", "Forest", "Both" };

    WINDOW *win = newwin(6, 20, (LINES-15)/2, (COLS+30)/2); 
    box(win, 0, 0);
    keypad(win, TRUE);
    wrefresh(win);

    while (1) {
        werase(win);
        box(win, 0, 0);

       
        for (int i = 0; i < 3; i++) {
            if (i == highlight) wattron(win, A_REVERSE);
            mvwprintw(win, i+1, 1, "%s", options[i]);
            if (i == highlight) wattroff(win, A_REVERSE);
        }

        wrefresh(win);
        c = wgetch(win);

        switch (c) {
            case KEY_UP:
                highlight--;
                if (highlight < 0) highlight = 2; 
                break;
            case KEY_DOWN:
                highlight++;
                if (highlight > 2) highlight = 0; 
                break;
            case 10: // Enter
                
                delwin(win);
                touchwin(stdscr);
                refresh();
                
                if (highlight == 0) return BIOME_SNOW;
                else if (highlight == 1) return BIOME_FOREST;
                else return BIOME_BOTH;
        }
    }
}

/**
 * @brief Menu for population type selection.
 * @return GameMode Selected game mode (NORMAL_MODE, FAST_MODE or BOTH_MODE).
 */
GameMode PopulationMenu(void) 
{
  
    cbreak();
    noecho();

    WINDOW *win = newwin(5, 20, (LINES-15)/2, (COLS+30)/2);
    box(win, 0, 0);
    keypad(win, TRUE);
     wrefresh(win);

    char *choices[3] = {"Normal", "Fast", "Both"};
    int highlight = 0;
    int choice;

    while (1)
    {
        werase(win);
        box(win, 0, 0);

        for (int i = 0; i < 3; i++)
        {
            if (i == highlight)
                wattron(win, A_REVERSE);
            mvwprintw(win, i + 1, 1, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }
        wrefresh(win);

        choice = wgetch(win);
        switch (choice) {
            case KEY_UP:
                highlight--;
                if (highlight < 0) highlight = 2;
                break;
            case KEY_DOWN:
                highlight++;
                if (highlight > 2) highlight = 0;
                break;
            case 10: // Enter
                delwin(win);
               
                 touchwin(stdscr);
                refresh();
                if (highlight == 0) return NORMAL_MODE;
                else if (highlight == 1) return FAST_MODE;
                else return BOTH_MODE;
        }
    }
}

/**
 * @brief Menu for board size selection (Big / Small).
 * @return BoardSize Selected BoardSize struct.
 */
BoardSize Boardsize(void) {
    int highlight = 0;
    int c;

    char *options[2] = { "Big", "Small" };

    WINDOW *win = newwin(5, 20, (LINES-15)/2, (COLS+30)/2);
    box(win, 0, 0);
    keypad(win, TRUE);
     wrefresh(win);

    while (1) {
        werase(win);
        box(win, 0, 0);

        for (int i = 0; i < 2; i++) {
            if (i == highlight) wattron(win, A_REVERSE);
            mvwprintw(win, i+1, 1, "%s", options[i]);
            if (i == highlight) wattroff(win, A_REVERSE);
        }

        wrefresh(win);
        c = wgetch(win);

        switch (c) {
            case KEY_UP:
            case KEY_DOWN:
                highlight = 1 - highlight;
                break;
            case 10: // Enter
                delwin(win);
                  touchwin(stdscr);
                refresh();
                return (highlight == 0) ? LARGE_BOARD : SMALL_BOARD;
        }
    }
}


/**
 * @brief Menu for loading presets or saved game.
 * * @return ready Selected pattern enum (Blinker, Glider or SavedGame).
 */
ready fileMenu(void)
{
    
     int highlight = 0;
  
    int c;

   char *options[3] = { "Blinker", "Glider", "SavedGame" };

    WINDOW *win = newwin(5, 20, (LINES-15)/2, (COLS+30)/2);
    box(win, 0, 0);
    keypad(win, TRUE);
    wrefresh(win);

    while (1) {
        werase(win);
        box(win, 0, 0);

        for (int i = 0; i < 3; i++) {
            if (i == highlight) wattron(win, A_REVERSE);
            mvwprintw(win, i+1, 1, "%s", options[i]);
            if (i == highlight) wattroff(win, A_REVERSE);
        }

        wrefresh(win);
        c = wgetch(win);

        switch (c) {
            case KEY_UP:
                highlight--;
                if (highlight < 0) highlight = 2;
                break;
            case KEY_DOWN:
                highlight++;
                if (highlight > 2) highlight = 0;
                break;
            case 10: // Enter
                
                delwin(win);
                touchwin(stdscr);
                refresh();
                
             if (highlight == 0) return Blinker;
                else if (highlight == 1) return Glider;
                else return SavedGame; 
        }
    }
}


/**
 * @brief Loads a game pattern from a text file to the board.
 * * Reads character by character. '1' is normal cell,
 * '2' is fast cell, others are empty.
 * * @param filename File name.
 * @param rows Board rows.
 * @param cols Board columns.
 * @param board Target array.
 * @return int 1 if success, 0 if failure.
 */
int loadPattern(const char *filename, int rows, int cols, cell board[rows][cols])
{
    // 1. Reset board
    memset(board, 0, sizeof(cell) * rows * cols);
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) return 0; 

    int row = 0; 
    int col = 0; 

    char ch;
    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == '\r') continue;
        if (ch == '\n') 
        {
            row++;
            col = 0; 
            continue;
        }

        if (row < rows && col < cols) 
        {
            if (ch == '1') {
                board[row][col].current = 1; // Normal (Blue)
            } 
            else if (ch == '2') {            // Fast (Red)
                board[row][col].current = 2; 
            }
            else if (ch == '0' || ch == ' ') {
                board[row][col].current = 0;
            }
        }
        col++;
    }

    fclose(file);
    return 1; 
}


/**
 * @brief Saves current board state to file.
 * * Writes numbers 0, 1 or 2.
 * * @param filename File name.
 * @param rows Rows.
 * @param cols Cols.
 * @param board Source array.
 * @return int 1 if success, 0 if failure.
 */
int savePattern(const char *filename, int rows, int cols, cell board[rows][cols])
{
    FILE *f = fopen(filename, "w");
    if (f == NULL) return 0;

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            
            fprintf(f, "%d", board[r][c].current);
        }
        fprintf(f, "\n"); 
    }
    fclose(f);
    return 1;
}

/**
 * @brief Saves game configuration settings.
 * * Saves "KEY=VALUE".
 * * @param filename File name.
 * @param size Board size.
 * @param mode Game mode.
 * @param biome Selected biome.
 * @param gens Max generations.
 */
void saveConfig(const char *filename, BoardSize size, GameMode mode, Biome biome, int gens)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL) return;

    fprintf(f, "ROWS=%d\n", size.rows);
    fprintf(f, "COLS=%d\n", size.cols);
    fprintf(f, "MODE=%d\n", mode);
    fprintf(f, "BIOME=%d\n", biome);
    fprintf(f, "ROUNDS=%d\n", gens);

    fclose(f);
}


/**
 * @brief Asks user for max rounds.
 * @return int User input integer.
 */
int askRounds(void) {
    int rounds = 0;
    char *msg = "How many rounds?";
    
    clear();
    
    int row = LINES / 2;
    int col = (COLS - strlen(msg)) / 2;

    mvprintw(row, col, "%s", msg);
    move(row + 1, col); 
    
    echo();
    scanw("%d", &rounds);
    noecho();
    
    return rounds;
}


/**
 * @brief Handles game end, saving and quitting.
 * * Displays Game Over screen. 's' to save, 'm' for menu, 'q' to quit.
 * * @param rows Rows.
 * @param cols Cols.
 * @param board Board array.
 * @return int 0 for Menu, 1 for Quit.
 */
int HandleEndGame(int rows, int cols, cell board[rows][cols])
{
    clear();
    char *msg1 = "Game Over!";
    char *msg2 = "Press 's' to Save, 'm' for Menu, or 'q' to Quit.";
    
    mvprintw(LINES/2 - 1, (COLS - strlen(msg1))/2, "%s", msg1);
    mvprintw(LINES/2 + 1, (COLS - strlen(msg2))/2, "%s", msg2);
    
    refresh();

    int ch = getch();
    
    // if s / S is pressed
    if (ch == 's' || ch == 'S')
    {
        // clear previous text
        move(LINES/2 + 1, 0); clrtoeol(); 
        
    
        if (savePattern("last_game.txt", rows, cols, board) == 1) 
        {
            // Success, save config too
            saveConfig("config.txt", selected_board, selected_mode, selected_biome, maxGenerations);
            
            char *msgSuccess = "Game saved successfully!";
            mvprintw(LINES/2 + 1, (COLS - strlen(msgSuccess))/2, "%s", msgSuccess);
        }
        else 
        {
            // Failed, show error
            char *msgErr = "ERROR: Could not save file! Check permissions.";
            attron(A_BOLD);
            mvprintw(LINES/2 + 1, (COLS - strlen(msgErr))/2, "%s", msgErr);
            attroff(A_BOLD);
        }

        
        char *msgNext = "Now press 'm' for Menu or 'q' to Quit.";
        mvprintw(LINES/2 + 3, (COLS - strlen(msgNext))/2, "%s", msgNext);
        
        refresh();
        
        // Wait for next input
        ch = getch(); 
    }

   // if m / M is pressed
    if (ch == 'm' || ch == 'M') 
    {
        return 0; // Return to menu
    }
    else 
    {
        return 1; // Quit
    }
}

/**
 * @brief Reads configuration from file.
 * * Sets global variables.
 * * @param filename File name.
 * @return int 1 if success, 0 if failed.
 */
int loadConfig(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (f == NULL) return 0;

    char line[50];
    int value;

    while (fgets(line, sizeof(line), f)) {
       
        if (sscanf(line, "ROWS=%d", &value) == 1) selected_board.rows = value;
        else if (sscanf(line, "COLS=%d", &value) == 1) selected_board.cols = value;
        else if (sscanf(line, "MODE=%d", &value) == 1) selected_mode = (GameMode)value;
        else if (sscanf(line, "BIOME=%d", &value) == 1) selected_biome = (Biome)value;
       
    }

    fclose(f);
    return 1;
}