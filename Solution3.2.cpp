#include <iostream>
#include "simpio.h"
#include "console.h"
#include "stack.h"

using namespace std;

int performOperation(int a, int b, char op) {
	if (op == '-') {
		return a - b;
	}
}


int calculateExpression(string s, char op) {

	Stack<int> exprStack;
	int currentValue = 0;
	bool isFirstNumber = true;

	for (int i = 0; i < s.length(); i++) {
		char curr = s[i];
		if (curr == '(') {
			exprStack.push(currentValue);
			isFirstNumber = true;
		} else if (curr == ')') {
			currentValue = performOperation(exprStack.pop(), currentValue, op);
		} else if (isdigit(curr)) {
			if (isFirstNumber) {
				currentValue = curr - '0';
				isFirstNumber = false;
			} else {
				currentValue = performOperation(currentValue, curr - '0', op);
			}
		} else if (curr == op) {

		}
	}

	return currentValue;
}



int main32() {

	cout << calculateExpression("2 - 9 - (2 - 1)", '-') << endl;

	return 0;
}


