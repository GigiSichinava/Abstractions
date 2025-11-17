#include <iostream>
#include "simpio.h"
#include "console.h"
#include "vector.h"

using namespace std;

const int SENTINEL = -1;

bool canComposeWith(int value, Vector<int>& v) {
	if (value == 0) {
		return true;
	}
	if (value < 0) {
		return false;
	}
	bool result = false;
	for (int i = 0; i < v.size(); i++) {
		result = result || canComposeWith(value - v[i], v);
	}

	return result;
}

int main82() {
	Vector<int> v;
	int money = getInteger("Enter amount you want to compose: ");

	while (true) {
		int a = getInteger("Enter value of the bill: ");
		if (a == SENTINEL) {
			break;
		} else {
			v.add(a);
		}
	}

	cout << "Can your money be composed?" << endl;
	cout << "Answer is: " << (canComposeWith(money, v) ? "Yes" : "No") << endl;

	return 0;
}