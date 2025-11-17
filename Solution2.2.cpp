#include <iostream>
#include "simpio.h"
#include "console.h"


using namespace std;

bool containsInteger(string s) {

	if (s.length() == 0) {
		return false;
	}

	for (int i = 0; i < s.length(); i++) {
		if (s[i] >= '0' && s[i] <= '9') {
			return true;
		}
	}

	return false;
}

int convertToInteger(string s) {
	if (s.length() == 0) {
		return 0;
	}

	return convertToInteger(s.substr(0, s.length() - 1)) * 10 + (s[s.length() - 1] - '0');
}

int main22() {
	string a = getLine("Enter your string: ");
	cout << "Your string contains integer: " << (containsInteger(a) ? "True" : "False") << endl;
	cout << "String converted to integer is: " << convertToInteger(a) << endl;


	return 0;
}