#include <iostream>
#include "simpio.h"
#include "console.h"
#include "vector.h"
#include "set.h"

using namespace std;

const int SENTINEL = -1;

void solve(int n, string& digits, Set<string>& result, string soFar) {
	result.add(soFar);

	if (soFar.length() == n) {
		return;
	}

	for (char ch : digits) {
		soFar.push_back(ch);
		solve(n, digits, result, soFar);
		soFar.pop_back();
	}
}

Set<string> getAllPossiblePasswords(int n, string nums) {
	Set<string> result;
	string soFar = "";

	solve(n, nums, result, soFar);
	return result;
}

int mainmidt23s1() {
	int n = getInteger("Enter max length: ");
	string digits = getLine("Enter string of digits: ");

	Set<string> passwords = getAllPossiblePasswords(n, digits);
	for (string password : passwords) {
		cout << password << ' ';
	}
	cout << endl;

	return 0;
}