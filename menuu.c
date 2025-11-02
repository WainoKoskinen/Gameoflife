#include <ncurses.h>
#include "Boardsize.h"

void start_game();

int menu()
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
        for (int i = 0; i < 2; i++)
        {
            if (i == highlight)
                wattron(win, A_REVERSE);
            mvwprintw(win, i + 1, 1, "%s", choices[i]);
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
            endwin();
            return highlight; // 0 = Play, 1 = Quit
        }
    }
}

int GameSettings()
{

    initscr();
    cbreak();
    noecho();
    start_color();

     init_pair(1, COLOR_BLUE, COLOR_BLACK); 
  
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
        for (int i = 0; i < 2; i++)
        {


            if (i == highlight)
                wattron(win, A_REVERSE | COLOR_PAIR(1));
            mvwprintw(win, i + 1, 1, "%s", choices[i]);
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
            endwin();
            return highlight;
        }
    }
}

int selected_biome = -1;       
int selected_population = -1;
BoardSize Boardsize();
BoardSize selected_board;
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
        for (int i = 0; i < 4; i++)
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
                    selected_population = PopulationMenu();
                else if(highlight == 2)
                selected_board = Boardsize();
                     else if (highlight == 3)
                {
                    delwin(win);
                    endwin();
                    touchwin(stdscr);
                refresh();
                    return 3; // Start game
                }
                break;
        }
    }
}





int BiomeMenu() {
    int highlight = 0;
    int choice = -1;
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
                choice = highlight;
                delwin(win);
                touchwin(stdscr);
                refresh();
                return choice; // 0 = Snow, 1 = Forest
        }
    }
}

GameMode PopulationMenu() 
{
    initscr();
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
                endwin();
                 touchwin(stdscr);
                refresh();
                if (highlight == 0) return NORMAL_MODE;
                else if (highlight == 1) return FAST_MODE;
                else return BOTH_MODE;
        }
    }
}


BoardSize Boardsize() {
    int highlight = 0;
    int choice = -1;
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

int fileMenu()
{
    char *options[2] = { "Blinker", "Glider" };
    return 0;
}