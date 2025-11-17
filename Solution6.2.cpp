#include <iostream>
#include "simpio.h"
#include "console.h"
#include "map.h"
#include "tokenscanner.h"
#include "foreach.h"

using namespace std;


void printWordCounts(string filename) {
	ifstream ifs(filename);
	TokenScanner scanner(ifs);
	scanner.ignoreWhitespace();
	scanner.addWordCharacters("'");

	Map<string, int> counts;

	while (scanner.hasMoreTokens()) {
		string word = scanner.nextToken();
		counts[word]++;
	}

	foreach(string word in counts) {
		cout << word << ": " << counts[word] << endl;
	}
}

int main62() {
	string s = getLine("Enter file name: ");
	printWordCounts(s);

	return 0;
}
