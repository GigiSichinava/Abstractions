#include <iostream>
#include "simpio.h"
#include "console.h"
#include "stack.h"

using namespace std;


struct intPair {
	int first;
	int second;
};

intPair fibPair(int n) {
	intPair result;

	if (n == 1) {
		result.first = 1;
		result.second = 1;
		return result;
	}

	intPair prevPair = fibPair(n - 1);


	result.first = prevPair.second;
	result.second = prevPair.first + prevPair.second;

	return result;

}

int fib(int n) {
	return fibPair(n).first;
}


int main34() {
	int n = getInteger("Enter your number: ");

	cout << fib(n) << endl;

	return 0;
}