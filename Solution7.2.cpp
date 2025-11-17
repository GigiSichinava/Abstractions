#include <iostream>
#include "simpio.h"
#include "console.h"
#include "queue.h"
#include "grid.h"
#include "random.h"
#include "set.h"

using namespace std;

/* Create Grid */
Grid<int> createRandomGrid(int width, int height, int mines) {
	if (mines > width * height) {
		throw invalid_argument("Too many mines!");
	}
	
	Grid<int> g(width, height);

	for (int i = 0; i < width; i++) {
		for (int j = 0; j < height; j++) {
			g[i][j] = 0;
		}
	}

	while (mines > 0) {
		int randomX = randomInteger(0, width - 1);
		int randomY = randomInteger(0, height - 1);
		if (g[randomX][randomY] != 1) {
			g[randomX][randomY] = 1;
			mines--;
		} else {
			continue;
		}
	}

	return g;
}

/* BFS with Queue */
bool canReach(Grid<int>& g, pair<int, int> start, pair<int, int> end) {
	Queue<pair<int, int> > Q;
	Set<pair<int, int> > visited;

	Q.enqueue(start);
	visited.add(start);

	while (!Q.isEmpty()) {
		pair<int, int> curr = Q.dequeue();
		if (curr == end) {
			return true;
		}

		pair<int, int> neighbor1 = make_pair(curr.first - 1, curr.second);
		pair<int, int> neighbor2 = make_pair(curr.first + 1, curr.second);
		pair<int, int> neighbor3 = make_pair(curr.first, curr.second - 1);
		pair<int, int> neighbor4 = make_pair(curr.first, curr.second + 1);

		Vector<pair<int, int> > neighbors;
		neighbors.add(neighbor1);
		neighbors.add(neighbor2);
		neighbors.add(neighbor3);
		neighbors.add(neighbor4);

		for (pair<int, int> neighbor : neighbors) {
			if (g.inBounds(neighbor.first, neighbor.second) && !g[neighbor.first][neighbor.second] && !visited.contains(neighbor)) {
				Q.enqueue(neighbor);
				visited.add(neighbor);
			}
		}
	}

	return false;

}

/* DFS with Recursion */
bool canReachRecursive(Grid<bool>& board, pair<int, int> start, pair<int, int> end, Set<pair<int, int> >& visited) {
	if (start == end) {
		return true;
	}

	visited.add(start);

	pair<int, int> neighbor1 = make_pair(start.first - 1, end.second);
	pair<int, int> neighbor2 = make_pair(start.first + 1, end.second);
	pair<int, int> neighbor3 = make_pair(start.first, end.second - 1);
	pair<int, int> neighbor4 = make_pair(start.first, end.second + 1);

	Vector<pair<int, int> > neighbors;
	neighbors.add(neighbor1);
	neighbors.add(neighbor2);
	neighbors.add(neighbor3);
	neighbors.add(neighbor4);

	for (pair<int, int> neighbor : neighbors) {
		if (board.inBounds(neighbor.first, neighbor.second) && !board[neighbor.first][neighbor.second] && !visited.contains(neighbor)) {
			if (canReachRecursive(board, neighbor, end, visited)){
				return true;
			}
		}
	}

	return false;
}

/* DFS with Stack */
bool canReachWithStack(Grid<bool>& board, pair<int, int> start, pair<int, int> end) {
	Stack<pair<int, int> > s;
	Set<pair<int, int> > visited;

	s.push(start);
	visited.add(start);

	while (!s.isEmpty()) {
		pair<int, int> curr = s.pop();

		if (curr == end) {
			return true;
		}

		pair<int, int> neighbor1 = make_pair(curr.first - 1, curr.second);
		pair<int, int> neighbor2 = make_pair(curr.first + 1, curr.second);
		pair<int, int> neighbor3 = make_pair(curr.first, curr.second - 1);
		pair<int, int> neighbor4 = make_pair(curr.first, curr.second + 1);
		Vector<pair<int, int> > neighbors;
		neighbors.add(neighbor1);
		neighbors.add(neighbor2);
		neighbors.add(neighbor3);
		neighbors.add(neighbor4);

		for (pair<int, int> neighbor : neighbors) {
			if (board.inBounds(neighbor.first, neighbor.second) && !board[neighbor.first][neighbor.second]
				&& !visited.contains(neighbor)) {
				s.push(neighbor);
				visited.add(neighbor);
			}
		}
	}
	return false;
}


int main72() {
	int width = getInteger("Enter grid width: ");
	int height = getInteger("Enter grid height: ");
	int mines = getInteger("Enter number of mines: ");

	Grid<int> g = createRandomGrid(width, height, mines);


	for (int i = 0; i < g.numRows(); i++) {
		for (int j = 0; j < g.numCols(); j++) {
			cout << g[i][j] << ' ';
		}
		cout << endl;
	}

	cout << endl;

	int startX = getInteger("Enter start point X: ");
	int startY = getInteger("Enter start point Y: ");
	int endX = getInteger("Enter end point X: ");
	int endY = getInteger("Enter end point Y: ");

	cout << "Start: " << g[startX][startY] << " End: " << g[endX][endY] << endl;


	pair<int, int> start = make_pair(startX, startY);
	pair<int, int> end = make_pair(endX, endY);
	


	if (g[startX][startY] == 1 || g[endX][endY] == 1) {
		cout << "NO" << endl;  
	} else {
		cout << (canReach(g, start, end) ? "YES" : "NO") << endl;
	}

	return 0;
}