#include <iostream>
#include "console.h"
#include "simpio.h"
#include "vector.h"
#include <algorithm>

using namespace std;

void solve(int n, int k, int soFar, int length, Vector<int>& result) {
	if (length == n) {
		result.add(soFar);
		return;
	}

	int lastDigit = soFar % 10;

	if (lastDigit + k <= 9) {
		solve(n, k, soFar * 10 + (lastDigit + k), length + 1, result);
	}

	if (k != 0 && lastDigit - k >= 0) {
		solve(n, k, soFar * 10 + (lastDigit - k), length + 1, result);
	}
}

Vector<int> numsSameConsecDiff(int n, int k) {
	Vector<int> result;
	int length = 1;

	for (int soFar = 1; soFar <= 9; soFar++) {
		solve(n, k, soFar, length, result);
	}

	sort(result.begin(), result.end());
	return result;
}

int mainmidt21s2() {
	int n = getInteger("Enter size: ");
	int k = getInteger("Enter difference: ");

	Vector<int> result = numsSameConsecDiff(n, k);
	for (int n : result) {
		cout << n << ' ';
	}
	cout << endl;

	return 0;
}