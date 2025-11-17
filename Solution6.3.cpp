#include <iostream>
#include "console.h"
#include "simpio.h"
#include "set.h"

using namespace std;

Set<string> reachableInOneSwap(Set<string>& words) {
	Set<string> newWords;

	for (string word : words) {
		for (int i = 0; i < word.length() - 1; i++) {
			string swapped = word;
			swap(word[i], word[i + 1]);
			newWords.add(word);
			swap(word[i], word[i + 1]);
		}
	}

	return words + newWords;
}

Set<string> reachableInNSwaps(Set<string>& words, int n) {
	if (n == 0) {
		return words;
	}
	words = reachableInOneSwap(words);
	return reachableInNSwaps(words, n - 1);
}

bool canReach(string word1, string word2) {
	Set<string> reachableFrom1;
	reachableFrom1.add(word1);
	
	Set<string> reachableFrom2;
	reachableFrom2.add(word2);


	reachableFrom1 = reachableInNSwaps(reachableFrom1, 2);
	reachableFrom2 = reachableInNSwaps(reachableFrom2, 2);

	return (reachableFrom1 * reachableFrom2).size() > 0;
}

int main63() {
	string word1 = getLine("Enter word 1: ");
	string word2 = getLine("Enter word 2: ");

	cout << (canReach(word1, word2) ? "YES" : "NO") << endl;

	return 0;
}