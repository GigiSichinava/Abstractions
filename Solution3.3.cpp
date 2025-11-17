#include <iostream>
#include "simpio.h"
#include "console.h"

using namespace std;

int fibonacci(int n) {
	if (n <= 1) {
		return n;
	}

	return fibonacci(n - 1) + fibonacci(n - 2);
}

int main33() {
	int a = getInteger("Enter your number: ");
	cout << fibonacci(a) << endl;

	return 0;
}