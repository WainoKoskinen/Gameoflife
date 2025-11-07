#include <stdio.h>
#include <string.h>
#include "Boardsize.h"

// käytetään globaalia selected_board, joka on määritelty main.c:ssä
extern BoardSize selected_board;


int loadPattern(const char *filename, cell board[25][30])
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Can't open file: %s\n", filename);
        return 1;
    }

    int r = 0, c = 0;
    int ch;

   
    while ((ch = fgetc(fp)) != EOF && r < 25) {
        if (ch == '0' || ch == '1') {
            board[r][c].current = ch - '0';
            c++;
            if (c >= 30) {
                c = 0;
                r++;
            }
        }
    }

    fclose(fp);
    return 0;
}