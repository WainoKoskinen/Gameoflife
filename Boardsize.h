#ifndef BOARDSIZE_H
#define BOARDSIZE_H
#include <ncurses.h>
/**
 * @file Boardsize.h
 * @brief Pelin vakiot, tietotyypit ja funktioiden esittelyt.
 * @author e2402230
 */


//vakio koot
#define SMALL_BOARD (BoardSize){25, 16}
#define LARGE_BOARD (BoardSize){40, 45}


/**
 * @brief Määrittelee pelilaudan koon.
 */
typedef struct{
      int rows;/**< Laudan rivien määrä */
      int cols;/**< Laudan sarakkeiden määrä */
    } BoardSize;

/**
 * @brief Yksittäisen solun tila.
 */
typedef struct {
  int current;/**< Solun tila nykyisellä kierroksella (0=tyhjä, 1=elävä, 2=nopea) */
  int future; /**< Solun laskettu tila seuraavalle kierrokselle */
} cell;


/**
 * @brief Pelimoodit, jotka määrittävät syntymissäännöt.
 */
typedef enum {
  NORMAL_MODE = 1, /**< Vain normaalit (siniset) solut syntyvät */
  FAST_MODE= 2, /**< Vain nopeat (punaiset) solut syntyvät */
  BOTH_MODE = 3 /**< Molemmat solutyypit voivat syntyä */
} GameMode;

/**
 * @brief Biomit, jotka vaikuttavat selviytymissääntöihin.
 */
typedef enum {
    BIOME_SNOW = 0, /**< Lumi-biomi: tiukemmat selviytymissäännöt */
    BIOME_FOREST = 1 /**< Metsä-biomi: löysemmät säännöt */
} Biome;

/**
 * @brief Valmiit kuviot tiedostovalikkoa varten.
 */
typedef enum{
  Blinker = 1,
  Glider = 2,
  SavedGame =3
} ready;


// menuu.c:ssä määritellyt funktiot 
GameMode PopulationMenu(void);
BoardSize Boardsize(void);
Biome BiomeMenu(void);
int askRounds(void);

// Tiedostojen käsittely
int loadPattern(const char *filename, int rows, int cols, cell board[rows][cols]);
int savePattern(const char *filename, int rows, int cols, cell board[rows][cols]);
void saveConfig(const char *filename, BoardSize size, GameMode mode, Biome biome, int gens);
int loadConfig(const char *filename);

// gameoflife1.c:ssä määritellyt funktiot 
int HandleEndGame(int rows, int cols, cell board[rows][cols]);
void start_game(BoardSize size, GameMode mode, Biome Biome, cell board[size.rows][size.cols]);
int HasFastLiveCells(int rows, int cols, cell board[rows][cols]);
int HasLiveCells(int rows, int cols, cell board[rows][cols]);
int CountLiveNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);
int CountFastNeighbors(int rows, int cols, cell board[rows][cols], int row, int col);

//extern globaalit muuttujat
// "extern" sana kertoo kaikille muille tiedostoille, että "nämä muuttujat
// ovat olemassa, voitte käyttää niitä."
extern int maxGenerations;
extern BoardSize selected_board;
extern GameMode selected_mode;
extern Biome selected_biome;

#endif

