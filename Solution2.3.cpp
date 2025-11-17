#include <iostream>
#include "simpio.h"
#include "console.h"


using namespace std;


int reminderModSeven(string s) {
	if (s.length() == 1) {
		return (s[0] - '0') % 7;
	}

	return (reminderModSeven(s.substr(0, s.length() - 1)) * 10 + (s[s.length() - 1] - '0')) % 7;
}


int main23() {
	string s = getLine("Enter your number: ");
	cout << reminderModSeven(s) << endl;

	return 0;
}