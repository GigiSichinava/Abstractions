#include <iostream>
#include <fstream>
#include "console.h"
#include "tokenscanner.h"
#include "stack.h"
#include "vector.h"

using namespace std;

void printInReverse(string inputFile, string outputFile) {
	Stack<string> s;
		
	ifstream inFile(inputFile);
	TokenScanner scanner(inFile);
	scanner.ignoreWhitespace();

	while (scanner.hasMoreTokens()) {
		string word = scanner.nextToken();
		s.push(word);
	}

	inFile.close();

	ofstream outFile(outputFile);
	while (!s.isEmpty()) {
		string word = s.pop();
		outFile << word << " ";
	}

	outFile << endl;
	outFile.close();

}

void writeOddAndEven(string inputFile, string outputFile) {
	Vector<string> v;

	ifstream inFile(inputFile);
	TokenScanner scanner(inFile);
	scanner.ignoreWhitespace();

	while (scanner.hasMoreTokens()) {
		string word = scanner.nextToken();
		v.add(word);
	}

	inFile.close();


	ofstream outFile(outputFile);
	for (int i = 0; i < v.size(); i += 2) {
		outFile << v[i] << " ";
	}

	for (int i = 1; i < v.size(); i += 2) {
		outFile << v[i] << " ";
	}

	outFile << endl;
	outFile.close();


}


int main42() {
	printInReverse("file.txt", "blank.txt");
	writeOddAndEven("file.txt", "blank.txt");

	return 0;
}