#include <stdio.h>

struct cell
{
  int current; /* current situation, which is visible on screen */
  int future;  /* temporary calculation area for next round calculation */
};

//funktio, jolla katsotaan elävän solun naaurit
int CountLiveNeighbors(struct cell board[9][9], int row, int column){
  int yhteenlasku = 0;
int rowi, columni; 

for(rowi = -1;rowi <= 1; rowi++){      //looppaa kaikki 8 naapuria sen takia (-1)-1
  for(columni =-1; columni <= 1;columni++){
    if(rowi == 0 && columni == 0) continue;
  }

  
}


return yhteenlasku;

}




int main()
{

  struct cell board[9][9] = {0, 0}; // board

  int boardB, boardA, row, column;

  for (boardA = 0; boardA < 9; boardA++)
  { // looppaa kaksi boardia ja antaa 0 jokaiseen
    for (boardB = 0; boardB < 9; boardB++)
    {
      board[boardA][boardB].current = 0;
    }
  }

  board[2][2].current = 1; // number 1:s are in [2][2]

  for (row = 0; row < 9; row++)
  {
    for (column = 0; column < 9; column++)
    {
      int LiveNeighbors = CountLiveNeighbors(board, row, column);

      if (board[row][column].current == 1)
      {
        if (LiveNeighbors < 2 || LiveNeighbors < 3)
          board[row][column].future = 0;
        else
          board[row][column].future = 1;
      }
      else
      {
        if (LiveNeighbors == 3)
          board[row][column].future == 1;
        else
          board[row][column].future == 0;
      }
    }
  }



}