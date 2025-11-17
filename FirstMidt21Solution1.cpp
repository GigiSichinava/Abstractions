#include <iostream>
#include "console.h"
#include "simpio.h"
#include "vector.h"

using namespace std;

void solve(int n, string symbols, string soFar, Vector<string>& result) {
	if (soFar.size() == n) {
		result.add(soFar);
		return;
	}

	for (int i = 0; i < symbols.size(); i++) {
		soFar.push_back(symbols[i]);
		solve(n, symbols, soFar, result);
		soFar.pop_back();
	}
}

Vector<string> generateCodes(int n, string symbols) {
	Vector<string> result;
	string soFar = "";
	
	solve(n, symbols, soFar, result);
	return result;
}

int mainmidt21s1() {
	int n = getInteger("Enter max size: ");
	string symbols = getLine("Enter symbols string: ");

	Vector<string> result = generateCodes(n, symbols);
	for (string str : result) {
		cout << str << ' ';
	}
	cout << endl;

	return 0;
}