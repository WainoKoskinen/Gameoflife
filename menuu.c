/* Menu valikko tehty moodlen videoiden ohjeiden mukaan*/

/**
 * @file menuu.c
 * @brief Käyttöliittymän, valikoiden ja tiedostonkäsittelyn toteutus.
 * @author e2402230
 * @date 2025-11-26
 *
 * @details Tämä tiedosto sisältää kaikki ncurses-pohjaiset valikot,
 * käyttäjän syötteiden lukemisen sekä pelitilanteen tallennuksen
 * ja latauksen tiedostoista.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "Boardsize.h"
#include <string.h>



/**
 * @brief Näyttää pelin päävalikon (Play / Quit).
 * * Luodaan ncurses-ikkuna, jossa käyttäjä voi valita nuolinäppäimillä
 * haluaako pelata vai lopettaa.
 * * @return int 0 jos käyttäjä valitsee "Play", 1 jos "Quit".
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

        //gameoflife teksti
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
 * @brief Valikko pelitavan valintaan (New Game / Files).
 * * @return int 0 jos "New Game", 1 jos "Files" (tallennetun lataus).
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

          //gameoflife teksti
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
 * @brief Uuden pelin asetusten konfigurointivalikko.
 * * Käyttäjä voi säätää tässä valikossa Biomin, Populaation ja Laudan koon
 * ennen pelin aloitusta ("Start").
 * * @return int Palauttaa 3 kun käyttäjä valitsee "Start".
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

           //gameoflife teksti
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
 * @brief Valikko biomin valintaan (Snow / Forest).
 * @return Biome Valittu biomi-enum (BIOME_SNOW tai BIOME_FOREST).
 */
Biome BiomeMenu(void) {
    int highlight = 0;
    
    int c;

    char *options[2] = { "Snow", "Forest" };

    WINDOW *win = newwin(5, 20, (LINES-15)/2, (COLS+30)/2); //uuden ikkunan luonti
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
                highlight--;
                if (highlight < 0) highlight = 1;
                break;
            case KEY_DOWN:
                highlight++;
                if (highlight > 1) highlight = 0;
                break;
            case 10: // Enter
               
                delwin(win);
                touchwin(stdscr);
                refresh();
                
                if (highlight == 0)
                    return BIOME_SNOW;
                else
                    return BIOME_FOREST;
        }
    }
}

/**
 * @brief Valikko populaation tyypin valintaan.
 * @return GameMode Valittu pelimoodi (NORMAL_MODE, FAST_MODE tai BOTH_MODE).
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
 * @brief Valikko pelilaudan koon valintaan (Big / Small).
 * @return BoardSize Valittu BoardSize-struct (LARGE_BOARD tai SMALL_BOARD).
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

//alempana kaikki file jutut


/**
 * @brief Valikko valmiin kuvion tai tallennetun pelin lataamiseen.
 * * @return ready Valittu kuvio-enum (Blinker, Glider tai SavedGame).
 */
ready fileMenu(void)
{
    
     int highlight = 0;
  
    int c;

   char *options[3] = { "Blinker", "Glider", "SavedGame" };

    WINDOW *win = newwin(5, 20, (LINES-15)/2, (COLS+30)/2); //uuden ikkunan luonti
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


//lataa tiedostosta valmiin gameoflifen

/**
 * @brief Lataa pelikuvion tekstitiedostosta pelilaudalle.
 * * Tiedosto luetaan merkki merkiltä. '1' tarkoittaa normaalia solua,
 * '2' nopeaa solua, muut merkit tulkitaan tyhjiksi.
 * * @param filename Ladattavan tiedoston nimi.
 * @param rows Laudan rivimäärä.
 * @param cols Laudan sarakemäärä.
 * @param board Kohdetaulukko, johon tila ladataan.
 * @return int 1 jos lataus onnistui, 0 jos tiedostoa ei voitu avata.
 */

int loadPattern(const char *filename, int rows, int cols, cell board[rows][cols])
{
    // 1. Nollaa lauta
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
                board[row][col].current = 1; // Normaali (Sininen)
            } 
            else if (ch == '2') {            //  Nopea (Punainen)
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

// Tallentaa pelilaudan nykytilan tiedostoon (Ending conditions)
/**
 * @brief Tallentaa pelilaudan nykytilan tiedostoon.
 * * Kirjoittaa tiedostoon riveittäin numeroita 0, 1 tai 2 vastaamaan solujen tilaa.
 * * @param filename Tallennettavan tiedoston nimi.
 * @param rows Laudan rivimäärä.
 * @param cols Laudan sarakemäärä.
 * @param board Taulukko, jonka tila tallennetaan.
 * @return int 1 jos onnistui, 0 jos tiedostoa ei voitu avata.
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

 //Tallentaa pelin asetukset tiedostoon (Configuration).
/**
 * @brief Tallentaa pelin konfiguraation (asetukset) tekstitiedostoon.
 * * Tallentaa muuttujat muodossa "KEY=VALUE".
 * * @param filename Tiedoston nimi (esim. "config.txt").
 * @param size Pelilaudan koko.
 * @param mode Pelimoodi.
 * @param biome Valittu biomi.
 * @param gens Kierrosten maksimimäärä.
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

// Kysyy kierrokset keskellä ruutua
/**
 * @brief Kysyy käyttäjältä kierrosmäärän (generations).
 * @return int Käyttäjän syöttämä kokonaisluku.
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

// Hoitaa pelin lopetuksen ja tallennuksen
// menuu.c
/**
 * @brief Hoitaa pelin päättymisen, tallennuksen ja poistumisen.
 * * Näytetään Game Over -ruutu ja annetaan käyttäjälle mahdollisuus
 * tallentaa peli ('s'), palata menuun ('m') tai lopettaa ('q').
 * * @param rows Laudan rivit.
 * @param cols Laudan sarakkeet.
 * @param board Pelilauta tallennusta varten.
 * @return int 0 jos palataan menuun, 1 jos ohjelma lopetetaan.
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
    
    //jos painaa s//S
    if (ch == 's' || ch == 'S')
    {
        // Siivotaan edelliset tekstit pois tieltä
        move(LINES/2 + 1, 0); clrtoeol(); 
        
    
        if (savePattern("last_game.txt", rows, cols, board) == 1) 
        {
            // Onnistui  Tallennetaan myös config
            saveConfig("config.txt", selected_board, selected_mode, selected_biome, maxGenerations);
            
            char *msgSuccess = "Game saved successfully!";
            mvprintw(LINES/2 + 1, (COLS - strlen(msgSuccess))/2, "%s", msgSuccess);
        }
        else 
        {
            // Epäonnistui  Näytetään virhe
            char *msgErr = "ERROR: Could not save file! Check permissions.";
            attron(A_BOLD); // Lihavoidaan virheteksti
            mvprintw(LINES/2 + 1, (COLS - strlen(msgErr))/2, "%s", msgErr);
            attroff(A_BOLD);
        }

        
        char *msgNext = "Now press 'm' for Menu or 'q' to Quit.";
        mvprintw(LINES/2 + 3, (COLS - strlen(msgNext))/2, "%s", msgNext);
        
        refresh();
        
        // Odotetaan seuraavaa valintaa
        ch = getch(); 
    }

   //jos painaa m // M
    if (ch == 'm' || ch == 'M') 
    {
        return 0; // Palaa Menuun
    }
    else 
    {
        return 1; // Lopeta ohjelma (Quit)
    }
}

// Lukee pelin asetukset tiedostosta
/**
 * @brief Lukee pelin asetukset (config.txt) tiedostosta.
 * * Asettaa globaalit muuttujat (selected_board, selected_mode, jne.)
 * tiedoston sisällön perusteella.
 * * @param filename Konfiguraatiotiedoston nimi.
 * @return int 1 jos luku onnistui, 0 jos tiedostoa ei löydy.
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