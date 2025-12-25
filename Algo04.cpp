#include <iostream>
#include <vector>

using namespace std;

/* Fenwick Tree implementation */
struct fenwickTree {
	vector<long long> tree;
	int size;

	/* Return lowest set of bit */
	int lowestBit(int x) {
		return x & -x;
	}

	/* Initialize tree */
	void init(int n) {
		size = n;
		tree.assign(size + 2, 0);
	}

	/* Add value at index */
	void add(int index, long long value){
		while (index <= size) {
			tree[index] += value;
			int step = lowestBit(index);
			index += step;
		}
	}

	/* Prefix sum query */
	long long queryPrefix(int index) {
		long long sum = 0;
		while (index > 0) {
			sum += tree[index];
			int step = lowestBit(index);
			index -= step;
		}
		return sum;
	}

	/* Point query using prefix sum */
	long long queryPoint(int index) {
		return queryPrefix(index);
	}
};

/* Helper method to read inputs */
void readInput(int& n, int& m, vector<int>& owner, vector<long long>& need, int& k, vector<int>& L, vector<int>& R, vector<long long>& X) {
	cin >> n >> m;

	owner.assign(m + 1, 0);
	for (int i = 1; i <= m; i++) {
		cin >> owner[i];
	}

	need.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		cin >> need[i];
	}

	cin >> k;

	L.assign(k + 1, 0);
	R.assign(k + 1, 0);
	X.assign(k + 1, 0);

	for (int i = 1; i <= k; i++) {
		cin >> L[i] >> R[i] >> X[i];
	}
}

/* Group sectors by their owning country */
void buildCountrySectors(int m, const vector<int>& owner, vector<vector<int>>& countrySectors) {
	for (int i = 1; i <= m; i++) {
		countrySectors[owner[i]].push_back(i);
	}
}

/* Initialize Parallel Binary Search bounds */
void initPBS(int n, int k, const vector<long long>& need, vector<int>& low, vector<int>& high, vector<bool>& done) {
	low.assign(n + 1, 1);
	high.assign(n + 1, k + 1);
	done.assign(n + 1, false);

	for (int i = 1; i <= n; i++) {
		if (need[i] <= 0) {
			low[i] = 0;
			high[i] = 0;
			done[i] = true;
		}
	}
}

/* Add value to given range */
void addRange(fenwickTree& fw, int left, int right, long long value, int m) {
	if (left <= right) {
		fw.add(left, value);
		if (right + 1 <= m) {
			fw.add(right + 1, -value);
		}
	} else {
		fw.add(left, value);
		fw.add(1, value);
		fw.add(right + 1, -value);
	}
}

/* Assign each country to BS midpoints */
bool assignMidpoints(
	int n, int k, const vector<int>& low, const vector<int>& high, const vector<bool>& done, vector<vector<int>>& checkAt) {
	bool active = false;
	checkAt.assign(k + 2, vector<int>());

	for (int i = 1; i <= n; i++) {
		if (!done[i] && low[i] < high[i]) {
			int mid = (low[i] + high[i]) / 2;
			checkAt[mid].push_back(i);
			active = true;
		}
	}
	return active;
}

/* Process all countries assigned to specific midpoint */
void processMidpoint(fenwickTree& fw, int time, const vector<vector<int>>& checkAt, const vector<vector<int>>& countrySectors, const vector<long long>& need, vector<int>& low, vector<int>& high, vector<bool>& done) {
	for (int country : checkAt[time]) {
		long long collected = 0;

		for (int sector : countrySectors[country]) {
			collected += fw.queryPoint(sector);
			if (collected >= need[country]) {
				break;
			}
		}
		if (collected >= need[country]) {
			high[country] = time;
		} else {
			low[country] = time + 1;
		}
	}
}

/* Main Parallel Binary Search process */
void parallelBS(int n, int m, int k, const vector<int>& L, const vector<int>& R, const vector<long long>& X, const vector<vector<int>>& countrySectors, const vector<long long>& need, vector<int>& low, vector<int>& high, vector<bool>& done) {
	fenwickTree fw;

	while (true) {
		vector<vector<int>> checkAt;
		if (!assignMidpoints(n, k, low, high, done, checkAt)) {
			break;
		}

		fw.init(m);

		for (int i = 1; i <= k; i++) {
			addRange(fw, L[i], R[i], X[i], m);
			processMidpoint(fw, i, checkAt, countrySectors, need, low, high, done);
		}

		for (int i = 1; i <= n; i++) {
			if (!done[i]) {
				if (low[i] > high[i]) {
					low[i] = k + 1;
					high[i] = k + 1;
					done[i] = true;
				} else if (low[i] == high[i]) {
					done[i] = true;
				}
			}
		}
	}
}

/* Print final answers */
void printResults(int n, int k, const vector<int>& low) {
	for (int i = 1; i <= n; i++) {
		if (low[i] == k + 1) {
			cout << "NIE\n";
		} else {
			cout << low[i] << "\n";
		}
	}
}

/* Main function */
int main() {
	int n, m, k;
	vector<int> owner, L, R;
	vector<long long> need, X;

	readInput(n, m, owner, need, k, L, R, X);

	vector<vector<int>> countrySectors(n + 1);
	buildCountrySectors(m, owner, countrySectors);

	vector<int> low;
	vector<int> high;
	vector<bool> done;

	initPBS(n, k, need, low, high, done);
	parallelBS(n, m, k, L, R, X, countrySectors, need, low, high, done);

	printResults(n, k, low);
	return 0;
}