#include <iostream>
#include "console.h"
#include "simpio.h"
#include "vector.h"

using namespace std;

long stringToLong(string s) {
	char* remaining;
	long answer;

	answer = strtol(s.c_str(), &remaining, 10);
	return answer;
}
bool isValidSplit(Vector<string>& nums) {
	if (nums.size() < 2) {
		return false;
	}
	for (int i = 1; i < nums.size(); i++) {
		if (stringToLong(nums[i - 1]) - stringToLong(nums[i]) != 1) {
			return false;
		}
	}
	return true;
}

bool solve(string s, Vector<string>& nums, int index) {
	if (index == s.size()) {
		return isValidSplit(nums);
	}

	string currString = "";
	for (int i = index; i < s.size(); i++) {
		currString.push_back(s[i]);
		nums.push_back(currString);
		if (solve(s, nums, i + 1)) {
			return true;
		}
		nums.remove(nums.size() - 1);
	}
	return false;
}


bool splitString(string s) {
	Vector<string> nums;
	int index = 0;

	return solve(s, nums, index);
}


int mainmidt22s1() {
	string s = getLine("Enter string: ");

	cout << splitString(s) << endl;

	return 0;
}