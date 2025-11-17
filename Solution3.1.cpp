#include <iostream>
#include "simpio.h"
#include "console.h"
#include "stack.h"

using namespace std;

const int SENTINEL = -1;

void reverseNumbers() {
	Stack<int> s;

	while (true) {
		int a = getInteger("Enter your number: ");
		if (a == SENTINEL) {
			break;
		}
		s.push(a);
	}

	while (!s.isEmpty()) {
		cout << s.pop() << " ";
	}

	cout << endl;
}


int main31() {
	reverseNumbers();

	return 0;
}


