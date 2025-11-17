#include <iostream>
#include "console.h"
#include "simpio.h"
#include "vector.h"

const int SENTINEL = -1;

using namespace std;

void solve(Vector<int>& list, int target, int index, int soFar, int& result) {
	if (index == list.size()) {
		if (abs(soFar - target) < abs(result - target)) {
			result = soFar;
		} else if (abs(soFar - target) == abs(result - target)) {
			result = min(result, soFar);
		}
		return;
	}

	solve(list, target, index + 1, soFar, result);
	solve(list, target, index + 1, soFar + list[index], result);
	solve(list, target, index + 1, soFar - list[index], result);
}

int findClosest(Vector<int>& list, int target) {
	int index = 0;
	int soFar = 0;
	int result = INT_MAX;

	solve(list, target, index, soFar, result);
	return result;
	
}

int mainmidt22s2() {
	Vector<int> list;
	while (true) {
		int a = getInteger("Enter number for list: ");
		if (a == SENTINEL) {
			break;
		} else {
			list.add(a);
		}
	}

	int target = getInteger("Enter target: ");
	
	cout << findClosest(list, target) << endl;

	return 0;
}