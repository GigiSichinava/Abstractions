#include <iostream>
#include "simpio.h"
#include "console.h"


using namespace std;

string swapSymbol(string s) {
	if (s.length() <= 1) {
		return s;
	}

	int index = 0;
	for (int i = 0; i < s.length(); i++) {
		if (s[i] < s[index]) {
			index = i;
		}
	}

	char tmp = s[0];
	s[0] = s[index];
	s[index] = tmp;

	return s;

}


int main21() {
	string a = getLine("Enter string: ");
	cout << "Swapped string looks like: " << swapSymbol(a) << endl;

	return 0;
}