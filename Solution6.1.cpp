#include <iostream>
#include "simpio.h"
#include "console.h"
#include "set.h"

using namespace std;

void printCharInformation() {
	string s1 = getLine("Enter first word: ");
	string s2 = getLine("Enter second word: ");

	Set<char> chars1;
	Set<char> chars2;
	Set<char> intersection;

	for (int i = 0; i < s1.length(); i++) {
		char curr = s1[i];
		if (s2.find(curr) == string::npos) {
			chars1.insert(curr);
		} else {
			intersection.insert(curr);
		}
	}

	for (int i = 0; i < s2.length(); i++) {
		char curr = s2[i];
		if (!intersection.contains(curr)) {
			chars2.insert(curr);
		}
	}

	cout << "Only in the first word: ";
	for (char c : chars1) {
		cout << c << ' ';
	}
	cout << endl;

	cout << "In intersection: ";
	for (char c : intersection) {
		cout << c << ' ';
	}
	cout << endl;

	cout << "Only in the second word: ";
	for (char c : chars2) {
		cout << c << ' ';
	}
	cout << endl;
}

int main61() {
	printCharInformation();
	

	return 0;
}