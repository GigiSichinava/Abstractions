#include <iostream>
#include "simpio.h"
#include "console.h"
#include "grid.h"
#include "random.h"

using namespace std;


void putRandomMines2(Grid<bool>& grid, int numMines) {

	for (int i = 0; i < numMines; i++) {
		int row = randomInteger(0, grid.numRows() - 1);
		int col = randomInteger(0, grid.numCols() - 1);

		while (grid[row][col]) {
			int row = randomInteger(0, grid.numRows() - 1);
			int col = randomInteger(0, grid.numCols() - 1);
		}

		grid[row][col] = true;
	}


}

int calculateHintForCell(Grid<bool>& board, int rowIndex, int colIndex) {
	if (board[rowIndex][colIndex]) {
		return -1;
	}

	int result = 0;
	for (int i = rowIndex - 1; i <= rowIndex + 1; i++) {
		for (int j = colIndex - 1; j <= colIndex + 1; j++) {
			if (board.inBounds(i, j) && board[i][j]) {
				result++;
			}
			
		}
	}

	return result;
}

void calculateHints(Grid<bool>& board, Grid<int>& hintBoard) {
	for (int i = 0; i < board.numRows(); i++) {
		for (int j = 0; j < board.numCols(); j++) {
			hintBoard[i][j] = calculateHintForCell(board, i, j);
		}
	}
}


int main53() {
	Grid<bool> g(4, 5);
	putRandomMines2(g, 6);
	for (int i = 0; i < g.nRows; i++) {
		for (int j = 0; j < g.nCols; j++) {
			cout << " " << g[i][j] << " ";
		}

		cout << endl;
	}

	cout << "" << endl;

	Grid<int> hintGrid(4, 5);
	calculateHints(g, hintGrid);
	for (int i = 0; i < hintGrid.numRows(); i++) {
		for (int j = 0; j < hintGrid.numCols(); j++) {
			if (hintGrid[i][j] == -1) {
				cout << hintGrid[i][j] << " ";
			} else {
				cout << " " << hintGrid[i][j] << " ";
			}
		}

		cout << endl;
	}



	return 0;
}