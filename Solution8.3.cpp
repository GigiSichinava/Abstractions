#include <iostream>
#include "simpio.h"
#include "console.h"
#include "vector.h"

using namespace std;

const int SENTINEL = -1;

bool subsetSum(int target, Vector<int>& v, int startIndex = 0) {
	if (target == 0) {
		return true;
	}
	if (startIndex == v.size()) {
		return false;
	}
	return(subsetSum(target - v[startIndex], v, startIndex + 1) || subsetSum(target, v, startIndex + 1));
}

int main83() {
	Vector<int> v;
	int sum = getInteger("Enter your number: ");

	while (true) {
		int a = getInteger("Put numbers in Vector: ");
		if (a == SENTINEL) {
			break;
		} else {
			v.add(a);
		}
	}

	cout << "Can we find sum of given number in subsets: " << (subsetSum(sum, v) ? "Yes" : "No") << endl;

	return 0;
}