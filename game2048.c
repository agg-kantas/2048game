#include <stdio.h>
#include <time.h>
#define MAX_N 8 /* μέγιστο μέγεθος πίνακα */
#define MIN_N 2 /* ελάχιστο μέγεθος πίνακα */
#define DEFAULT_N 4 /* προεπιλεγμένο μέγεθος πίνακα */
#define TARGET 2048 /* πλακίδιο-στόχος */
#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

int count_empty(int board[MAX_N][MAX_N], int n){
	int sum=0; int i=0; int j=0;
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			if (board[i][j] == 0){
				sum++;
					}
				}
			}
	return sum;
	}

int max_tile(int board[MAX_N][MAX_N], int n){
	int max=0; int i=0; int j=0;
	for (i=0; i<n; i++){
		for (j=0; j<n; j++){
			if (board[i][j]>max){
				max = board[i][j];
					}
				}
			}
	return max;
	}

//void copy_board(int dst[MAX_N][MAX_N], int src[MAX_N][MAX_N], int n)

int main() {
	int board[MAX_N][MAX_N] = {0};
	int n=DEFAULT_N;
	//srand(time(NULL));
	int empty = count_empty(board,n);
	printf("The sum of all empty cells are: %d\n",empty);
	int max = max_tile(board,n);
	printf("The maximum value of any cell in the board is: %d\n",max);
	return 0;
	}



