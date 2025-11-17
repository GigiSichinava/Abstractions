#include <iostream>
#include "console.h"
#include "vector.h"
#include "set.h"
#include "grid.h"

using namespace std;

bool hamiltonRec(Grid<bool>& graph, Vector<int>& resultCycle, Set<int>& visited) {
    if (visited.size() == graph.numRows()) {
        return true;
    }

    int lastVertex = resultCycle.size() == 0 ? 1 : resultCycle[resultCycle.size() - 1];
    for (int i = 0; i < graph.numCols(); i++) {
        if (visited.contains(i) && (lastVertex == -1 || graph[lastVertex][i])) {
            resultCycle.add(i);
            visited.add(i);

            if (hamiltonRec(graph, resultCycle, visited)) {
                return true;
            }

            resultCycle.remove(resultCycle.size() - 1);
            visited.remove(i);
        }
    }
    return false;
}

bool hasHamiltonCycle(Grid<bool>& graph, Vector<int>& resultCycle) {
    Set<int> visited;
    return hamiltonRec(graph, resultCycle, visited);

    return false;
}

bool canColoredWith(Grid<bool>& graph, Vector<int>& coloringResult, int colorIndex) {
    int newVertex = coloringResult.size();

    for (int i = 0; i < coloringResult.size(); i++) {
        if (graph[newVertex][i] && coloringResult[i] == colorIndex) {
            return false;
        }
    }
    return true;
}

bool canColored(Grid<bool>& graph, int colorCount, Vector<int>& coloringResult) {
    if (coloringResult.size() == graph.numRows()) {
        return true;
    }

    for (int i = 0; i < colorCount; i++) {
        if (canColoredWith(graph, coloringResult, i)) {
            coloringResult.add(i);

            if (canColored(graph, colorCount, coloringResult)) {
                return true;
            }

            coloringResult.remove(coloringResult.size() - 1);
        }
    }
}

int main11() {

/*   0 1 1 0 1
     1 0 1 0 0
     1 1 0 1 0
     0 0 1 0 1
     1 0 0 1 0   */

    Grid<bool> graph(5, 5);
    graph[0][1] = true; graph[0][2] = true; graph[0][4] = true; graph[1][0] = true; graph[1][2] = true;
    graph[0][1] = true; graph[0][2] = true; graph[0][4] = true; graph[1][0] = true; graph[1][2] = true; 
    graph[2][0] = true; graph[2][1] = true; graph[2][3] = true; graph[3][2] = true; graph[3][4] = true;
    graph[4][0] = true; graph[4][3] = true;

    /* Task 11.1 */
    Vector<int> resultCycle;
    cout << hasHamiltonCycle(graph, resultCycle) << endl;
    for (int i = 0; i < resultCycle.size(); i++) {
        cout << resultCycle[i] << " ";
    }
    cout << endl;

    /* Task 11.2 */
    Vector<int> coloringResult;
    cout << canColored(graph, 3, coloringResult) << endl;
    for (int i = 0; i < coloringResult.size(); i++) {
        cout << coloringResult[i] << " ";
    }
    cout << endl;

    return 0;
}
