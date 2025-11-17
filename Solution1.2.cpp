#include <iostream>
#include "simpio.h"
#include "console.h"

using namespace std;

const int SENTINEL = -1;

bool isPowerOfTwo(int n) {
	if (n % 2 == 1) {
		return (n == 1);
	}
	return isPowerOfTwo(n / 2);
}


int main102() {
while (true) {
	int a = getInteger("Enter your number: ");
	if (a == SENTINEL) break;
	cout << (isPowerOfTwo(a) ? "True" : "False") << endl;
}
return 0;
}