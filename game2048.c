#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_N 8 /* μέγιστο μέγεθος πίνακα */
#define MIN_N 2 /* ελάχιστο μέγεθος πίνακα */
#define DEFAULT_N 4 /* προεπιλεγμένο μέγεθος πίνακα */
#define TARGET 2048 /* πλακίδιο-στόχος */
#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3


//counts the empty tiles on the board by iterating over every single one and checking if they equal to 0
int count_empty(int board[MAX_N][MAX_N], int n){
	int sum=0;
	int i;
	int j;
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			if (board[i][j] == 0){
				sum++;
			}
		}
	}
	return sum;
}


//stores the maximum value of any tile by iterating over them and comparing them to the previous set max value
int max_tile(int board[MAX_N][MAX_N], int n){
	int max=0;
	int i;
	int j;
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			if (board[i][j]>max){
				max = board[i][j];
			}
		}
	}
	return max;
}


//copies every single tile from the source array to the destination array by iterating through each tile
void copy_board(int dst[MAX_N][MAX_N], int src[MAX_N][MAX_N], int n){
	int i;
	int j;
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			dst[i][j] = src[i][j];
		}
	}
}


//adds a random tile (either 2 or 4 depending on chance) to an empty spot on the board
int add_random_tile(int board[MAX_N][MAX_N], int n){
	int i;
	int j;
	int empty = count_empty(board,n);
	int tile = 2;
	int value = rand() % 10; //digits 0-9, 10% chance for the value to be equal to 0
	if (value==0){
		tile = 4;
	}
	if (empty==0){
		return 0;
	}
	int random_number = rand() % empty; //gets a random number from 0 to empty cells-1
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			if (board[i][j]==0){
				if (random_number==0){ //if the board is empty and the random_number variable is equal to 0, then that is the cell that the tile is supposed to be placed on
					board[i][j]=tile;
					return 1;
				}
				random_number--; //else if the cell is empty but the random_number hasn't yet hit 0, we decrease it by 1 until we find the cell we're supposed to add a tile given by our random number
			}
		}
	}
	return 0;
}


//makes every cell be equal to 0 in the board, then adds 2 random tiles using the add_random_tile function twice
void init_board(int board[MAX_N][MAX_N], int n){
	int i;
	int j;
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			board[i][j]=0;
		}
	}
	add_random_tile(board,n);
	add_random_tile(board,n);
}


//function that merges every cell on any given row by sliding towards the left and returns the points given
int slide_row_left(int row[], int n){
	int score = 0;
 	int i;
 	int j;
 	int stop;
 	int sum;
	int merged=-1;
	for (i=1; i<n; i++){ //checks every cell starting from the second one since first cant slide left
		stop=0;
		sum=0;
		if (row[i]!=0){ //checks if it isnt empty
			j=i;
			while (j>0 && stop!=1){ //checks every cell left of current one
				if (row[j]==row[j-1] && merged!=j-1){ //merges cells, adds a flag for merged cell and adds the sum to score
					sum=(row[j]+row[j-1]);
					row[j-1]=sum;
					score = score+sum;
					row[j]=0;
					stop=1;
					merged=j-1; //flags the newly merged cell
				}
				else if (row[j-1]!=0){ //not mergeable
					stop=1;
				}
				else if (row[j-1]==0){ //slides left if there are empty cells
					row[j-1]=row[j];
					row[j]=0;
				}
				j--;
			}
		}
	}
	return score;
}


//flips every cell on every row from left to right
void reverse_rows(int board[MAX_N][MAX_N], int n){
	int i;
	int j;
	int right;
	int temporary;
	for (i=0; i<n; i++){
		for (j=0; j<n/2; j++){ //flips every cell starting from the most left with the most right until the halfway point so as to not flip every cell to the same starting position
			right = n-(j+1);
			temporary = board[i][j];
			board[i][j] = board[i][right];
			board[i][right] = temporary;
		}
	}
}


//changes every row into a column, and vice versa
void transpose(int board[MAX_N][MAX_N], int n){
	int i;
	int j;
	int temporary;
	for (i=0; i<n; i++){
		for (j=i+1;j <n; j++){ //starts off with j=i+1 so that j>i always and each row and column pair is only swapped once
			temporary = board[i][j];
			board[i][j] = board[j][i];
			board[j][i] = temporary;
		}
	}
}


void temporary_board_print(int board[MAX_N][MAX_N], int n){
	int i;
	int j;
        for (i=0; i<n; i++){
                for (j=0; j<n; j++){
                        printf("%d ", board[i][j]);
                }
                printf("\n");
        }
}


int main(){
	int board[MAX_N][MAX_N] = {0};
	int n=DEFAULT_N;
	srand(time(NULL));
	int random_tile = add_random_tile(board,n);
	printf("The random tile that was added is: %d\n",random_tile);
	int empty = count_empty(board,n);
	printf("The sum of all empty cells are: %d\n",empty);
	int max = max_tile(board,n);
	printf("The maximum value of any cell in the board is: %d\n",max);
	int i;
	int score=0;
	//temporary board check;
	init_board(board,n);
	temporary_board_print(board,n);
	for (i=0; i<n; i++){
		reverse_rows(board,n);
		score = score+slide_row_left(board[i],n);
		reverse_rows(board,n);
	}
	printf("New score is: %d\n",score);
	int test_board[MAX_N][MAX_N] = {
   	 {2, 4, 8, 16},
   	 {0, 2, 4, 0},
   	 {0, 0, 2, 0},
 	 {0, 0, 0, 4}
	};
	temporary_board_print(test_board,n);
	transpose(test_board,n);
	temporary_board_print(test_board,n);
	return 0;
}
