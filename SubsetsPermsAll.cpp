#include <iostream>
#include "simpio.h"
#include "console.h"
#include "vector.h"
#include "set.h"
#include <algorithm>

using namespace std;

const int SENTINEL = -1;

/* Generating Subsets */
void generateSubsets(Vector<int>& nums, Vector<int>& soFar, int index, Vector<Vector<int>>& result) {
    if (index == nums.size()) {
        result.add(soFar);
        return;
    }

    generateSubsets(nums, soFar, index + 1, result);
    soFar.add(nums[index]);
    generateSubsets(nums, soFar, index + 1, result);
    soFar.remove(soFar.size() - 1);
}

/* Generating Subsets Iteratively with duplicate handling */
void generateSubsetsIteratively(Vector<int>& nums, Vector<int>& soFar, int index, Vector<Vector<int>>& result) {
    result.add(soFar);

    for (int i = index; i < nums.size(); i++) {
        // Skip duplicates to generate unique subsets
        if (i > index && nums[i] == nums[i - 1]) {
            continue;
        }

        soFar.add(nums[i]);
        generateSubsetsIteratively(nums, soFar, i + 1, result);
        soFar.remove(soFar.size() - 1);
    }
}

/* Generating Permutations */
void generatePermutations(Vector<int>& nums, Vector<int>& soFar, Set<int>& used, Vector<Vector<int>>& result) {
    if (soFar.size() == nums.size()) {
        result.add(soFar);
        return;
    }

    for (int i = 0; i < nums.size(); i++) {
        if (!used.contains(nums[i])) {
            
            soFar.add(nums[i]);
            used.add(nums[i]);

            generatePermutations(nums, soFar, used, result);

            soFar.remove(soFar.size() - 1);
            used.remove(nums[i]);
        }
    }
}

/* Generating Permutations Iteratively with duplicate handling */
void generatePermutationsIteratively(Vector<int>& vec, Vector<int>& soFar, Vector<bool>& used, Vector<Vector<int>>& result) {
    if (soFar.size() == vec.size()) {
        result.add(soFar);
        return;
    }

    for (int i = 0; i < vec.size(); i++) {
        if (used[i]) {
            continue;
        }

        // Skip duplicates to generate unique permutations
        if (i > 0 && vec[i] == vec[i - 1] && !used[i - 1]) {
            continue;
        }

        used[i] = true;
        soFar.add(vec[i]);
        generatePermutationsIteratively(vec, soFar, used, result);
        soFar.remove(soFar.size() - 1);
        used[i] = false;
    }
}

/* Generating All Possibilities */
void generateAllPossibilities(Vector<int>& vec, Vector<int>& soFar, Vector<Vector<int>>& result) {
    if (soFar.size() == vec.size()) {
        result.add(soFar);
        return;
    }

    for (int i = 0; i < vec.size(); i++) {
        soFar.add(vec[i]);
        generateAllPossibilities(vec, soFar, result);
        soFar.remove(soFar.size() - 1);
    }
}

/* Creating Vector */
Vector<int> createVector() {
    Vector<int> vec;
    while (true) {
        int a = getInteger("Enter number for vector: ");
        if (a == SENTINEL) {
            break;
        } else {
            vec.add(a);
        }
    }
    return vec;
}

int main314314() {
    Vector<int> vec = createVector();
    sort(vec.begin(), vec.end());  // Sort the input to handle duplicates

    /* Generating Subsets */
    Vector<Vector<int>> subsetResult;
    Vector<int> soFar;
    cout << endl << "Subsets: " << endl;
    generateSubsets(vec, soFar, 0, subsetResult);
    cout << subsetResult << endl;

    /* Generating Subsets Iteratively with duplicate handling */
    Vector<Vector<int>> iterativeSubsetResult;
    soFar.clear();
    cout << endl << "Unique Subsets (iterative with duplicate handling): " << endl;
    generateSubsetsIteratively(vec, soFar, 0, iterativeSubsetResult);
    cout << iterativeSubsetResult << endl;

    /* Generating Permutations */
    Vector<Vector<int>> permutationResult;
    Set<int> used;
    soFar.clear();
    cout << endl << "Permutations: " << endl;
    generatePermutations(vec, soFar, used, permutationResult);
    cout << permutationResult << endl;

    /* Generating Permutations Iteratively with duplicate handling */
    Vector<Vector<int>> iterativePermutationResult;
    Vector<bool> usedVec(vec.size(), false);
    soFar.clear();
    cout << endl << "Unique Permutations (iterative with duplicate handling): " << endl;
    generatePermutationsIteratively(vec, soFar, usedVec, iterativePermutationResult);
    cout << iterativePermutationResult << endl;

    /* Generating All Possibilities */
    Vector<Vector<int>> allPossibilitiesResult;
    soFar.clear();
    cout << endl << "All possibilities: " << endl;
    generateAllPossibilities(vec, soFar, allPossibilitiesResult);
    cout << allPossibilitiesResult << endl;

    return 0;
}