#include <iostream>
#include "simpio.h"
#include "console.h"


using namespace std;


int gcd(int a, int b) {
	if (b == 0) {
		return a;
	}

	return gcd(b, a % b);
}

void countGcd() {

	int a = getInteger("Enter first number: ");
	while (a <= 0) {
		a = getInteger("Enter valid number: ");
	}
	cout << a << endl;

	int b = getInteger("Enter second number: ");
	while (b <= 0) {
		b = getInteger("Enter valid number: ");
	}

	cout << b << endl;

	int result = gcd(a, b);
	cout << "GCD of " << a << " and " << b << " is: " << result << endl;

}



int main103() {
	countGcd();

	return 0;
}