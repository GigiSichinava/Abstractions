#include <iostream>
#include "console.h"
#include "simpio.h"
#include "set.h"

using namespace std;

const int SENTINEL = -1;

int reduce(int initialValue, Vector<int> values, int(combine)(int, int)) {
	for (int value : values) {
		initialValue = combine(initialValue, value);
	}

	return initialValue;
}

int add(int a, int b) {
	return a + b;
}


int main71(){ 
	int initialValue = getInteger("Enter first value: ");

	Vector<int> values;
	while (true) {
		int value = getInteger("Enter your number: ");
		if (value == SENTINEL) {
			break;
		}
		values.add(value);
	}

	cout << reduce(initialValue, values, add) << endl;

	return 0;
}