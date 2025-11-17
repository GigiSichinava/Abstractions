#include <iostream>
#include "simpio.h"
#include "console.h"

using namespace std;

const int SENTINEL = -1;


void minMaxMid() {
	int count = 0;
	int sum = 0;
	int maxNum = INT_MIN;
	int minNum = INT_MAX;

	while (true) {
		int a = getInteger("Enter your number: ");
		if (a == SENTINEL) {
			break;
		}


		minNum = min(a, minNum);
		maxNum = max(a, maxNum);
		sum += a;
		count++;

		if (count == 0) {
			cout << "You have not entered any number" << endl;
			return;
		}

	}

	cout << "Min: " << minNum << endl;
	cout << "Max: " << maxNum << endl;
	cout << "Mid: " << (double)sum / count << endl;

}


int main101() {
	minMaxMid();
	return 0;
}