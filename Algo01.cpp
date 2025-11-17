#include <iostream>
#include <vector>

using namespace std;

const int maxInput = 1000000;

long long countDivisors(vector<int>& maxExp, int m) {

	long long divisors = 1;
	for (int i = 1; i <= maxInput; i++) {
		if (maxExp[i] > 0) {
			if (m <= 1000) {
				divisors = divisors * (maxExp[i] + 1);
			} else {
				divisors = (divisors * (maxExp[i] + 1)) % m;
			}
		}
	}

	return divisors;
}

long long findAnswer(int divisors, int size, int mod) {

	long long answer = (divisors - size) % mod;
	if (answer < 0) {
		answer = answer + mod;
	}

	return answer;
}

int mainAlgo01() {

	int n, m;
	cin >> n >> m;

	vector<int> arr(n);
	for (int i = 0; i < n; i++) {
		cin >> arr[i];
	}

	vector<int> maxExp(maxInput + 1, 0);

	for (int i = 0; i < arr.size(); i++) {
		int number = arr[i];

		for (int j = 2; j * j <= number; j++) {
			int numExp = 0;
			while (number % j == 0) {
				numExp++;
				number = number / j;
			}
			if (numExp > 0 && numExp > maxExp[j]) {
				maxExp[j] = numExp;
			}
		}
		if (number > 1 && maxExp[number] == 0) {
			maxExp[number] = 1;
		}
	}

	long long divisors = countDivisors(maxExp, m);

	long long answer = findAnswer(divisors, arr.size(), m);

	cout << answer << endl;

	return 0;
}