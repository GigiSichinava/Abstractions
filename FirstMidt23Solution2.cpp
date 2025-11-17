#include <iostream>
#include "console.h"
#include "simpio.h"
#include "vector.h"

using namespace std;

const int SENTINEL = -1;

bool solve(Vector<int>& matchsticks, int index, Vector<int>& parts, int target) {
	if (index == matchsticks.size()) {
		return (parts[0] == target && parts[1] == target && parts[2] == target && parts[3] == target);
	}

	for (int i = 0; i < parts.size(); i++) {
		if (parts[i] + matchsticks[index] > target) {
			continue;
		}
		
		parts[i] += matchsticks[index];
		if (solve(matchsticks, index + 1, parts, target)) {
			return true;
		}
		parts[i] -= matchsticks[index];

		if (parts[i] == 0) {
			break;
		}
	}
	return false;
}

bool makesquare(Vector<int>& matchsticks) {
	Vector<int> parts(4, 0);
	int index = 0;

	int sum = 0;
	for (int i = 0; i < matchsticks.size(); i++) {
		sum += matchsticks[i];
	}
	if (sum % 4 != 0) {
		return false;
	}

	int target = sum / 4;
	return solve(matchsticks, index, parts, target);
}

int mainmidt23s2() {
	Vector<int> matchsticks;
	while (true) {
		int a = getInteger("Enter number for matchstick vector: ");
		if (a == SENTINEL) {
			break;
		} else {
			matchsticks.add(a);
		}
	}

	cout << makesquare(matchsticks) << endl;
	return 0;

}