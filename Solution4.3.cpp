#include <iostream>
#include <fstream>
#include "console.h"
#include "tokenscanner.h"
#include "stack.h"
#include "vector.h"
#include "cctype";

using namespace std;


void charCount(string inputFile) {
	int arr[26];
	for (int i = 0; i < 26; i++) {
		arr[i] = 0;
	}

	ifstream inFile(inputFile);
	char c;
	while (inFile.get(c)){
		if (isalpha(c)) {
			arr[tolower(c) - 'a']++;
		}
	}

	inFile.close();
	
	for (char i = 'a'; i < 'z'; i++) {
		cout << i << ": " << arr[i - 'a'] << endl;
	}
}

int mai43() {
	charCount("file.txt");

	return 0;
}