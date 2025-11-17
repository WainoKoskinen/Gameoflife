/* Menu valikko tehty moodlen videoiden ohjeiden mukaan*/


#include <ncurses.h>
#include "Boardsize.h"

#include <string.h>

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

int GameSettings(void)
{

   
    cbreak();
    noecho();
    

    int height = 15;
    int width = 30;
    int starty = (LINES - height) / 2;
    int startx = (COLS - width) / 2;

    WINDOW *win = newwin(height, width, starty, startx);
     wbkgd(win, COLOR_PAIR(1));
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
                wattron(win, A_REVERSE | COLOR_PAIR(1));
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

ready fileMenu(void)
{
    
     int highlight = 0;
  
    int c;

   char *options[2] = { "Blinker", "Glider" };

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
                    return Blinker; //blinker
                else
                 return Glider; //glider
        }
    }
}


//lataa tiedostosta valmiin gameoflifen
int loadPattern(const char *filename, int rows, int cols, cell board[rows][cols])
{
      // Nollaa koko lauta ensin (tärkeää muureille)
    memset(board, 0, sizeof(cell) * rows * cols);
    
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        
        return 0; 
    }

   

    int row = 1; // Aloitetaan riviltä 1 (muurin sisäpuoli)
    int col = 1; // Aloitetaan sarakkeesta 1 (muurin sisäpuoli)

    char ch;
    while ((ch = fgetc(file)) != EOF)
    {
        // Tarkistetaan, että pysytään laudan sisällä (ennen muuria)
        if (row >= rows - 1 || col >= cols - 1) {
            // Kuvio on liian iso, lopetetaan lataus
            break; 
        }

        if (ch == '1')
        {
            board[row][col].current = 1; // Aseta normaali solu
            col++;
        }
        else if (ch == '0' || ch == ' ')
        {
            board[row][col].current = 0; // Varmistetaan tyhjä (vaikka memset teki jo)
            col++;
        }
        else if (ch == '\n') 
        {
            row++;
            col = 1; // Palauta sarake muurin viereen
        }
    
    }

    fclose(file);
    return 1; 
}

// Tallentaa pelilaudan nykytilan tiedostoon (Ending conditions)
void savePattern(const char *filename, int rows, int cols, cell board[rows][cols])
{
    FILE *f = fopen(filename, "w");
    if (f == NULL) return;

    // Käydään läpi koko lauta ja tallennetaan se
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            // Jos solu on elossa (1 tai 2), tallenna '1'. Muuten '0'.
            if (board[r][c].current > 0) 
                fprintf(f, "1");
            else 
                fprintf(f, "0");
        }
        fprintf(f, "\n"); 
    }
    fclose(f);
}


 //Tallentaa pelin asetukset tiedostoon (Configuration).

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