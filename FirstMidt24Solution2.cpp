/* RUNABLE CODE IN EXAM FILE */

#include "vector.h"

struct dominoT {
	int left;
	int right;
};

int solve(Vector<dominoT>& tiles, dominoT ends) {
	if (tiles.size() == 0) {
		return 0;
	}

	int result = 0;
	for (int i = 0; i < tiles.size(); i++) {
		dominoT curr = tiles[i];

		if (ends.left == -1) {
			tiles.remove(i);

			dominoT newEnds = curr;
			int newPoints = 0;
			if ((newEnds.left + newEnds.right) % 5 == 0) {
				newPoints = newEnds.left + newEnds.right;
			}
			result = max(result, newPoints + solve(tiles, newEnds));
			tiles.insert(i, curr);
			continue;
		}

		if (curr.right == ends.left || curr.left == ends.left) {
			tiles.remove(i);

			dominoT newEnds = ends;
			newEnds.left = (curr.left == ends.left ? curr.right : curr.left);
			int newPoints = 0;
			if ((newEnds.left + newEnds.right) % 5 == 0) {
				newPoints = newEnds.left + newEnds.right;
			}
			result = max(result, newPoints + solve(tiles, newEnds));
			tiles.insert(i, curr);
		}

		if (curr.left == ends.right || curr.right == ends.right) {
			tiles.remove(i);

			dominoT newEnds = ends;
			newEnds.right = (curr.left == ends.right ? curr.right : curr.left);
			int newPoints = 0;
			if ((newEnds.left + newEnds.right) % 5 == 0) {
				newPoints = newEnds.left + newEnds.right;
			}
			result = max(result, newPoints + solve(tiles, newEnds));
			tiles.insert(i, curr);
		}
	}
	return result;
}

int bestScoreDomino(Vector<dominoT>& tiles) {
	Vector<dominoT> used;

	return solve(tiles, dominoT{ -1, -1 });
}