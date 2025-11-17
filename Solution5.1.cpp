#include <iostream>
#include "simpio.h"
#include "console.h"
#include "grid.h"
#include "random.h"

using namespace std;

void putRandomMines(Grid<bool>& g, double probability) {
	for (int i = 0; i < g.nRows; i++) {
		for (int j = 0; j < g.nCols; j++) {
			g[i][j] = randomChance(probability);
		}
	}

}


int main51() {
	Grid<bool> g(4, 5);
	putRandomMines(g, 0.4);
	for (int i = 0; i < g.nRows; i++) {
		for (int j = 0; j < g.nCols; j++) {
			cout << g[i][j] << " ";
		}

		cout << endl;
	}


	return 0;
}