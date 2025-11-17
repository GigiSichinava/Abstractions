#include <iostream>
#include "simpio.h"
#include "console.h"
#include "grid.h"
#include "random.h"

using namespace std;

void putMinesRandomly(Grid<bool>& g, double probability) {
	for (int i = 0; i < g.nRows; i++) {
		for (int j = 0; j < g.nCols; j++) {
			g[i][j] = randomChance(probability);
		}
	}

}

void putRandomMines(Grid<bool>& grid, int numMines) {
	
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


int main52() {
	Grid<bool> g(4, 5);
	putMinesRandomly(g, 0.4);
	for (int i = 0; i < g.nRows; i++) {
		for (int j = 0; j < g.nCols; j++) {
			cout << g[i][j] << " ";
		}

		cout << endl;
	}


	return 0;
}