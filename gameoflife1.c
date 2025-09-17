#include <stdio.h>

struct cell
{
 int current; /* current situation, which is visible on screen */
 int future; /* temporary calculation area for next round calculation */
 };

int main(){

struct cell board [9] [9] = {0, 0}; //board

int boardB, boardA;

for(boardA=0;boardA<9;boardA++) { //looppaa kaksi boardia ja antaa 0 jokaiseen
   for(boardB=0;boardB<9;boardB++)  {
   board[boardA][boardB].current=0; } } 


  board[2][2].current = 1; //ensin annettaan 1 naihin kohtiin
  


  
}


