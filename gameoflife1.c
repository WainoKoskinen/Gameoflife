/**
 * file:    gameoflife1.c
 * author:  e2402230
 * date:    21.09.2025
 * version: 1.1
 *
 *@file gameoflife1.c
 * @brief Contains the main game loop and logic rules.
 *
 * @details Game of Life rules in this implementation:
 * - Cell dies of loneliness (0-1 neighbors).
 * - Cell dies of overpopulation (4+ neighbors).
 * - Cell survives with 2-3 neighbors.
 * - New cell is born with 3 neighbors.
 * - Different biomes and modes adjust these limits.
 * - BIOME_BOTH: Left half acts as Snow, Right half acts as Forest.
 */

/* Includes */
#include <stdio.h>
#include <ncurses.h>
#include "Boardsize.h"
#include <string.h>

/* Internal functions */
int CountFastNeighbors(int rows, int cols,  cell board[rows][cols], int row, int col);
int CountLiveNeighbors(int rows, int cols,  cell board[rows][cols], int row, int col);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);

/**
 * @brief Starts the main game loop.
 * * Handles drawing with ncurses, calculating generations, and
 * managing game speed.
 * * @param size Board dimensions.
 * @param mode Game Mode (NORMAL, FAST, BOTH).
 * @param biome Selected Biome (SNOW, FOREST, BOTH).
 * @param board Pointer to the game board array.
 */
void start_game(BoardSize size, GameMode mode, Biome biome, cell board[size.rows][size.cols])
{
    // Color setup
    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLUE);   // Normal cell
    init_pair(3, COLOR_RED, COLOR_RED);     // Fast cell

    // Setup background colors for different biomes
    // Pair 2: Snow (White bg)
    init_pair(2, COLOR_BLACK, COLOR_WHITE); 
    // Pair 4: Forest (Green bg)
    init_pair(4, COLOR_BLACK, COLOR_GREEN); 

    int generation = 1;

    // Main loop
    while ((HasLiveCells(size.rows, size.cols, board) || HasFastLiveCells(size.rows, size.cols, board))
           && generation <= maxGenerations)
    {
        // Loop only active area (inside walls)
        for (int row = 1; row < size.rows -1; row++)
        {
            for (int column = 1; column < size.cols -1; column++)
            {
                // Calculate neighbors
                int liveNeighbors = CountLiveNeighbors(size.rows, size.cols, board, row, column);
                int fastNeighbors = CountFastNeighbors(size.rows, size.cols, board, row, column);

                // Determine Effective Biome for this specific cell
                Biome effective_biome = biome;
                
                if (biome == BIOME_BOTH) {
                    // --- CHANGED LOGIC: LEFT / RIGHT SPLIT ---
                    // Left half is Snow, Right half is Forest
                    if (column < size.cols / 2) {
                        effective_biome = BIOME_SNOW;
                    } else {
                        effective_biome = BIOME_FOREST;
                    }
                }

                // Decide future state based on current cell type
                switch(board[row][column].current) {
                    case 1: // Normal cell rules
                        if (effective_biome == BIOME_SNOW) {
                            // Snow rules: Survives only with exactly 3 neighbors
                            if(liveNeighbors != 3)
                                board[row][column].future = 0; 
                            else
                                board[row][column].future = 1; 
                        } else {
                            // Forest rules: Survives with 2 or 3 neighbors
                            if(liveNeighbors < 2 || liveNeighbors > 3)
                                board[row][column].future = 0; 
                            else
                                board[row][column].future = 1;
                        }
                        break;

                    case 2: // Fast cell rules
                        if (effective_biome == BIOME_SNOW) {
                            // Snow rules: Survives with 2 or 3 fast neighbors
                            if(fastNeighbors < 2 || fastNeighbors > 3)
                                board[row][column].future = 0; 
                            else
                                board[row][column].future = 2; 
                        } else {
                            // Forest rules: Survives with 1-4 fast neighbors
                            if(fastNeighbors < 1 || fastNeighbors > 4)
                                board[row][column].future = 0; 
                            else
                                board[row][column].future = 2; 
                        }
                        break;

                    case 0: // Empty cell rules
                        if (mode == NORMAL_MODE) 
                        {
                            // Only blue can be born
                            if (liveNeighbors == 3)
                                board[row][column].future = 1;
                            else
                                board[row][column].future = 0;
                        } 
                        else if (mode == FAST_MODE) 
                        {
                            // Only red can be born
                            if (fastNeighbors == 3)
                                board[row][column].future = 2;
                            else
                                board[row][column].future = 0;
                        }
                        else // BOTH MODE
                        {
                            // Both can be born
                            if(liveNeighbors == 3) // Normal wins ties
                                board[row][column].future = 1;
                            else if(fastNeighbors == 3)
                                board[row][column].future = 2;
                            else
                                board[row][column].future = 0;
                        }
                        break;
                }
            }
        }

        // Update loop (Copy future to current)
        for (int row = 0; row < size.rows; row++)
        {
            for (int column = 0; column < size.cols; column++)
            {
                board[row][column].current = board[row][column].future;
            }
        }

        clear();
        // Drawing loop
        for (int row = 0; row < size.rows; row++)
        {
            move(row + 1, 0);
            for (int column = 0; column < size.cols; column++)
            {
                if (board[row][column].current == 1)
                {
                    // Draw Normal (Blue)
                    attron(COLOR_PAIR(1));
                    printw("  ");
                    attroff(COLOR_PAIR(1));
                }
                else if (board[row][column].current == 2)
                {
                    // Draw Fast (Red)
                    attron(COLOR_PAIR(3));
                    printw("  ");
                    attroff(COLOR_PAIR(3));
                }
                else
                {
                    // Draw Empty based on Biome background color
                    int color_pair = 2; // Default to Snow (White)

                    if (biome == BIOME_FOREST) {
                        color_pair = 4; // Green
                    } else if (biome == BIOME_BOTH) {
                        // --- CHANGED LOGIC: LEFT / RIGHT SPLIT ---
                        // Check split: Left is Snow (White), Right is Forest (Green)
                        if (column < size.cols / 2) {
                            color_pair = 2; // White
                        } else {
                            color_pair = 4; // Green
                        }
                    } else {
                        // BIOME_SNOW
                        color_pair = 2;
                    }

                    attron(COLOR_PAIR(color_pair));
                    printw("  ");
                    attroff(COLOR_PAIR(color_pair));
                }
            }
        }

        generation++;
        refresh();
        napms(1000);  
    }
}

/**
 * @brief Counts "Normal" (type 1) neighbors.
 * @param rows Board rows.
 * @param cols Board columns.
 * @param board Game board.
 * @param row Cell row.
 * @param col Cell column.
 * @return int Number of neighbors.
 */
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col) {
    int sum = 0; 
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < rows && c >= 0 && c < cols) {
                if (board[r][c].current == 1)
                    sum++; 
            }
        }
    }
    return sum;
}

/**
 * @brief Counts "Fast" (type 2) neighbors.
 * @param rows Board rows.
 * @param cols Board columns.
 * @param board Game board.
 * @param row Cell row.
 * @param col Cell column.
 * @return int Number of neighbors.
 */
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col) {
    int sum = 0;
    for(int i=-1;i<=1;i++){
        for(int j=-1;j<=1;j++){
            if(i==0 && j==0) continue;
            int r = row+i, c = col+j;
            if(r>=0 && r<rows && c>=0 && c<cols){
                if(board[r][c].current==2)
                 sum++;
            }
        }
    }
    return sum;
}


/**
 * @brief Checks if there are any normal cells alive.
 * @return 1 if yes, 0 if no.
 */
int HasLiveCells(int rows, int cols, cell board[rows][cols])
{
  for (int row = 1; row < rows - 1; row++)
    for (int col = 1; col < cols - 1; col++)
      if (board[row][col].current == 1)
        return 1;
  return 0;
}

/**
 * @brief Checks if there are any fast cells alive.
 * @return 1 if yes, 0 if no.
 */
int HasFastLiveCells(int rows, int cols,cell board[rows][cols])
{
  for (int row = 1; row < rows - 1; row++)
    for (int col = 1; col < cols - 1; col++)
      if (board[row][col].current == 2)
        return 1;
  return 0;
}

/**
 * brief: License Information
 * ... (License text kept as provided) ...
 */