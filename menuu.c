#include <ncurses.h>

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

int Biome()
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
        "Snow",
        "Forest",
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
            return highlight; // 0 = Snow, 1 = Forest
        }
    }
}

int Population()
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
        "1",
        "2",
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
            return highlight; // 0 = 1, 1 = 2
        }
    }
}

int file()
{
    return 0;
}