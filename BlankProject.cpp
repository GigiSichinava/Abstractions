#include <iostream>
#include <array>
#include <algorithm>
#include <climits>

using namespace std;

/* RGB: 0,1,2 */
const int numColors = 3;
const int greenIndex = 1;

/* Struct representing a tree node with left and right children */
struct Node {
	
	Node* left;
	Node* right;

	Node() {
		left = NULL;
		right = NULL;
	}
};

/* Recursively parse the tree from the input string */
Node* parseTree(const string& s, int& index) {
	
	char currChar = s[index];
	index += 1;
	Node* node = new Node();

	if (currChar == '0') {
		return node;
	} else if (currChar == '1') {
		node->left = parseTree(s, index);
	} else if (currChar == '2') {
		node->left = parseTree(s, index);
		node->right = parseTree(s, index);
	}
	return node;
}

/* Return the DP result for a leaf node */
array<pair<int, int>, 3> getLeafDP(int findColor) {
	
	array<pair<int, int>, 3> leafDP;

	for (int colorIndex = 0; colorIndex < numColors; colorIndex++) {
		if (colorIndex == findColor) {
			leafDP[colorIndex] = make_pair(1, 1);
		} else {
			leafDP[colorIndex] = make_pair(0, 0);
		}
	}
	return leafDP;
}

/* Helper method to create an empty DP array */
array<pair<int, int>, 3> createEmptyDP() {
	
	array<pair<int, int>, 3> emptyDP;
	emptyDP = { make_pair(0, 0), make_pair(0, 0), make_pair(0, 0) };
	
	return emptyDP;
}

/* Recursively calculate DP for each node */
array<pair<int, int>, 3> calculateAnswer(Node* node, int findColor) {
	
	if (node == NULL) {
		return createEmptyDP();
	}

	if (node->left == NULL && node->right == NULL) {
		return getLeafDP(findColor);
	}

	array<pair<int, int>, 3> leftDP = createEmptyDP();
	array<pair<int, int>, 3> rightDP = createEmptyDP();

	if (node->left != NULL) {
		leftDP = calculateAnswer(node->left, findColor);
	}

	if (node->right != NULL) {
		rightDP = calculateAnswer(node->right, findColor);
	}

	array<pair<int, int>, 3> answerDP;

	for (int currNodeColor = 0; currNodeColor < numColors; currNodeColor++) {
		int minGreen = INT_MAX;
		int maxGreen = INT_MIN;

		if (node->left != NULL && node->right == NULL) {
			for (int LchildNodeColor = 0; LchildNodeColor < numColors; LchildNodeColor++) {
				if (LchildNodeColor == currNodeColor) {
					continue;
				}
				minGreen = min(minGreen, leftDP[LchildNodeColor].first);
				maxGreen = max(maxGreen, leftDP[LchildNodeColor].second);
			}
		} else if (node->left == NULL && node->right != NULL) {
			for (int RchildNodeColor = 0; RchildNodeColor < numColors; RchildNodeColor++) {
				if (RchildNodeColor == currNodeColor) {
					continue;
				}
				minGreen = min(minGreen, rightDP[RchildNodeColor].first);
				maxGreen = max(maxGreen, rightDP[RchildNodeColor].second);
			}
		} else if (node->left != NULL && node->right != NULL) {
			for (int LchildNodeColor = 0; LchildNodeColor < numColors; LchildNodeColor++) {
				if (LchildNodeColor == currNodeColor) {
					continue;
				}
				for (int RchildNodeColor = 0; RchildNodeColor < numColors; RchildNodeColor++) {
					if (RchildNodeColor == currNodeColor || RchildNodeColor == LchildNodeColor) {
						continue;
					}
					minGreen = min(minGreen, leftDP[LchildNodeColor].first + rightDP[RchildNodeColor].first);
					maxGreen = max(maxGreen, leftDP[LchildNodeColor].second + rightDP[RchildNodeColor].second);
				}
			}
		}

		if (currNodeColor == greenIndex) {
			minGreen += 1;
			maxGreen += 1;
		}

		answerDP[currNodeColor] = make_pair(minGreen, maxGreen);
	
	}
	return answerDP;
}

/* Main function: read tree string, build tree, calculate and print answers */
int main() {
	string input;
	cin >> input;
	
	int startingPos = 0;
	Node* root = parseTree(input, startingPos);

	array<pair<int, int>, 3> dp = calculateAnswer(root, greenIndex);

	int minGreen = dp[0].first;
	minGreen = min(minGreen, dp[1].first);
	minGreen = min(minGreen, dp[2].first);

	int maxGreen = dp[0].second;
	maxGreen = max(maxGreen, dp[1].second);
	maxGreen = max(maxGreen, dp[2].second);

	cout << maxGreen << " " << minGreen << endl;

	return 0;
}