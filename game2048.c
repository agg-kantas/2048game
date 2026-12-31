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
	for (i=1; i<n; i++){ //checks every cell starting from the second one since first cant slide left
		stop=0;sum=0;
		if (row[i]!=0){ //checks if it isnt empty
			j=i;
			while (j>0 && stop!=1){ //checks every cell left of current one
				if (row[j]==row[j-1]){ //merges cells and adds the sum to score
					sum=(row[j]+row[j-1]);
					row[j-1]=sum;
					score = score+sum;
					row[j]=0;
					stop=1;
				}
				else if (row[j-1]!=0){ //not mergeable
					stop=1;
				}
				else if (row[j-1]==0){ //slides left is there are empty cells
					row[j-1]=row[j];
					row[j]=0;
				}
				j--;
			}
		}
	}
	return score;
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

//temp board check for hard edge cases
static void print_row(const int *row, int n)
{
	int i;

	for (i=0; i<n; i++) {
		printf("%d ", row[i]);
	}
	printf("\n");
}

int main() {
	int board[MAX_N][MAX_N] = {0};
	int n=DEFAULT_N;
	srand(time(NULL));
	init_board(board,n);
	int random_tile = add_random_tile(board,n);
	printf("The random tile that was added is: %d\n",random_tile);
	int empty = count_empty(board,n);
	printf("The sum of all empty cells are: %d\n",empty);
	int max = max_tile(board,n);
	printf("The maximum value of any cell in the board is: %d\n",max);
	int i;
	int score=0;
	//temporary board check
	temporary_board_print(board,n);
	for (i=0; i<n; i++){
		score = score+slide_row_left(board[i],n);
	}
	printf("New score is: %d\n",score);
	temporary_board_print(board,n); //check if the slide function worked
	int r1[4] = {2, 0, 0, 2};
	int r2[4] = {2, 2, 2, 0};
	int r3[4] = {2, 2, 4, 4};
	int r4[4] = {2, 4, 2, 0};
	int score2=0;

	print_row(r2, 4);
	score = slide_row_left(r2, 4);
	print_row(r2, 4);
	printf("score: %d\n", score2);
	return 0;
}
