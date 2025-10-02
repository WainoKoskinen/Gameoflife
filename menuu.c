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

   while (1) {
        werase(win);
        box(win, 0, 0);
        for (int i = 0; i < 2; i++) {
            if (i == highlight) wattron(win, A_REVERSE);
            mvwprintw(win, i + 1, 1, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }
        wrefresh(win);

        choice = wgetch(win);
        switch (choice) {
            case KEY_UP: highlight = (highlight + 1) % 2; break;
            case KEY_DOWN: highlight = (highlight + 1) % 2; break;
            case 10: // Enter
                endwin();
                return highlight; // 0 = Play, 1 = Quit
        }
   }

}

   int GameSettings(){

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

    char *choices[3] = {
        "Land",
        "Population",
        "Files"
    };
    int choice;
    int highlight = 0;

   while (1) {
        werase(win);
        box(win, 0, 0);
        for (int i = 0; i < 3; i++) {
            if (i == highlight) wattron(win, A_REVERSE);
            mvwprintw(win, i + 1, 1, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }
       wrefresh(win);

        choice = wgetch(win);
        switch (choice) {
            case KEY_UP:
                highlight--;
                if (highlight < 0) highlight = 2; // wrap around last
                break;
            case KEY_DOWN:
                highlight++;
                if (highlight > 2) highlight = 0; // wrap around first
                break;
            case 10: // Enter
                endwin();
                return highlight; // 0 = Land, 1 = Population, 2 = Files
        }
    }
}