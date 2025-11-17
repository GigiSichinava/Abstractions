#include <iostream>
#include <fstream>
#include "console.h"
#include "tokenscanner.h"
#include "stack.h"

using namespace std;


int main41() {
	TokenScanner scanner;
	Stack<string> wordStack;

	scanner.ignoreWhitespace();
	
	ifstream inputFile;
	inputFile.open("input.txt");
	scanner.setInput(inputFile);

	while (scanner.hasMoreTokens()) {
		wordStack.push(scanner.nextToken());
	}

	inputFile.close();
	
	
	ofstream outputFile;
	outputFile.open("output.txt");

	while (!wordStack.isEmpty()) {
		cout << wordStack.pop();
		if (!wordStack.isEmpty()) {
			outputFile << " ";
		} else {
			outputFile << endl;
		}
	}

	outputFile.close();

	return 0;
}