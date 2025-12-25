#include <iostream>
#include <vector>
#include <array>
#include <string>

using namespace std;

const int numColors = 5;

/* Build a segment tree and initialize structure */
struct SegmentTree {
	int size;
	vector<array<int, numColors>> colorCount;
	vector<array<char, numColors>> lazyMapping;
	vector<bool> hasLazy;

	SegmentTree(string& inputString) {
		size = inputString.size() - 1;
		int treeSize = size * 4;

		colorCount.assign(treeSize, array<int, numColors>{});
		lazyMapping.assign(treeSize, array<char, numColors>{});
		hasLazy.assign(treeSize, false);

		buildTree(1, 1, size, inputString);
	}

	/* Helper method to initialize nodes while building the tree */
	void initializeNode(int node) {
		for (int color = 0; color < numColors; color++) {
			lazyMapping[node][color] = color;
			colorCount[node][color] = 0;
		}
		hasLazy[node] = false;
	}

	/* Helper method to merge children while building the tree */
	void mergeChildren(int node) {
		for (int color = 0; color < numColors; color++) {
			colorCount[node][color] = colorCount[node * 2][color] + colorCount[node * 2 + 1][color];
		}
	}

	/* Method to build a tree from input string */
	void buildTree(int nodeIndex, int leftIndex, int rightIndex, string& inputString) {
		initializeNode(nodeIndex);

		if (leftIndex == rightIndex) {
			int color = inputString[leftIndex] - 'a';
			colorCount[nodeIndex][color] = 1;
			return;
		}

		int middleIndex = (leftIndex + rightIndex) / 2;
		buildTree(nodeIndex * 2, leftIndex, middleIndex, inputString);
		buildTree(nodeIndex * 2 + 1, middleIndex + 1, rightIndex, inputString);

		mergeChildren(nodeIndex);
	}

	/* Helper method to update counts using given remap */
	void remapCounts(int nodeIndex, array<char, numColors>& remap) {
		array<int, numColors> newCount{};
		for (int color = 0; color < numColors; color++) {
			int mapped = remap[color];
			newCount[mapped] += colorCount[nodeIndex][color];
		}
		colorCount[nodeIndex] = newCount;
	}

	/* Helper method to compose lazy mappings */
	void composeLazy(int nodeIndex, array<char, numColors>& remap) {
		array<char, numColors> newMapping{};
		for (int color = 0; color < numColors; color++) {
			newMapping[color] = remap[lazyMapping[nodeIndex][color]];
		}
		lazyMapping[nodeIndex] = newMapping;
	}

	/* Apply remap to given node */
	void applyRemap(int nodeIndex, array<char, numColors>& remap) {
		remapCounts(nodeIndex, remap);
		composeLazy(nodeIndex, remap);
		hasLazy[nodeIndex] = true;
	}

	/* Method to push lazy mapping to child nodes */
	void pushDown(int nodeIndex) {
		if (!hasLazy[nodeIndex]) {
			return;
		}

		applyRemap(nodeIndex * 2, lazyMapping[nodeIndex]);
		applyRemap(nodeIndex * 2 + 1, lazyMapping[nodeIndex]);

		for (int color = 0; color < numColors; color++) {
			lazyMapping[nodeIndex][color] = color;
		}
		hasLazy[nodeIndex] = false;
	}

	/* Method to recolor all occurrences of color within the given segment */
	void recolorSegment(int nodeIndex, int leftIndex, int rightIndex, int queryLeft, int queryRight, int fromColor, int toColor) {
		if (queryRight < leftIndex || rightIndex < queryLeft) {
			return;
		}

		if (queryLeft <= leftIndex && rightIndex <= queryRight) {
			array<char, numColors> remap;
			for (int color = 0; color < numColors; color++) {
				remap[color] = color;
			}
			remap[fromColor] = toColor;
			applyRemap(nodeIndex, remap);
			return;
		}

		pushDown(nodeIndex);
		int middleIndex = (leftIndex + rightIndex) / 2;
		recolorSegment(nodeIndex * 2, leftIndex, middleIndex, queryLeft, queryRight, fromColor, toColor);
		recolorSegment(nodeIndex * 2 + 1, middleIndex + 1, rightIndex, queryLeft, queryRight, fromColor, toColor);

		for (int color = 0; color < numColors; color++) {
			colorCount[nodeIndex][color] = colorCount[nodeIndex * 2][color] + colorCount[nodeIndex * 2 + 1][color];
		}
	}

	/* Method to find proper position for color */
	int findKthColor(int nodeIndex, int leftIndex, int rightIndex, int color, int neededCount) {
		if (leftIndex == rightIndex) {
			return leftIndex;
		}

		pushDown(nodeIndex);
		int middleIndex = (leftIndex + rightIndex) / 2;
		int leftCount = colorCount[nodeIndex * 2][color];

		if (leftCount >= neededCount) {
			return findKthColor(nodeIndex * 2, leftIndex, middleIndex, color, neededCount);
		} else {
			return findKthColor(nodeIndex * 2 + 1, middleIndex + 1, rightIndex, color, neededCount - leftCount);
		}
	}

	/* Method to write final resolved colors into string result */
	void buildResult(int nodeIndex, int leftIndex, int rightIndex, string& result) {
		if (leftIndex == rightIndex) {
			int chosenColor = 0;
			while (chosenColor < numColors && colorCount[nodeIndex][chosenColor] == 0) {
				chosenColor++;
			}
			char finalColor = 'a' + chosenColor;
			result[leftIndex] = finalColor;
			return;
		}

		pushDown(nodeIndex);
		int middleIndex = (leftIndex + rightIndex) / 2;
		buildResult(nodeIndex * 2, leftIndex, middleIndex, result);
		buildResult(nodeIndex * 2 + 1, middleIndex + 1, rightIndex, result);
	}
};

/* Main function */
int main() {
	int n, m;

	cin >> n >> m;

	string bulbs;
	cin >> bulbs;

	bulbs = " " + bulbs;

	SegmentTree segmentTree(bulbs);

	while (m) {
		int p;
		char fromChar, toChar;
		cin >> p >> fromChar >> toChar;

		m--;

		if (fromChar != toChar) {
			int fromColor = fromChar - 'a';
			int toColor = toChar - 'a';
			int position = segmentTree.findKthColor(1, 1, n, fromColor, p);
			segmentTree.recolorSegment(1, 1, n, 1, position, fromColor, toColor);
		}
		
	}

	string answer(n + 1, 'a');
	segmentTree.buildResult(1, 1, n, answer);

	for (int i = 1; i <= n; i++) {
		cout << answer[i];
	}

	cout << '\n';

	return 0;

}