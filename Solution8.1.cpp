#include <iostream>
#include "simpio.h"
#include "console.h"
#include "vector.h"

using namespace std;

const int SENTINEL = -1;

int findMin(Vector<int>& v, int startIndex = 0) {
	if (startIndex == v.size() - 1) {
		return v[startIndex];
	}
	return min(v[startIndex], findMin(v, startIndex + 1));

}

int main81() {
	Vector<int> v;
	while (true) {
		int a = getInteger("Enter your number: ");
		if (a == SENTINEL) {
			break;
		} else {
			v.add(a);
		}
	}

	cout << "Min number in the vector is: " << findMin(v) << endl;

	return 0;
}