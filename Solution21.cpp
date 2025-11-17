#include <iostream>
#include "console.h"
#include "BinarySearchTree.h"

using namespace std;


bst::bst() {
	root = NULL;
}

void bst::deleteSubtree(Node* subtree) {
	if (subtree == NULL) {
		return;
	}

	deleteSubtree(subtree->left);
	deleteSubtree(subtree->right);
	delete(subtree);
}

bst::~bst() {
	deleteSubtree(root);
}

bool bst::contains(Node* subtreeRoot, int val) {
	if (subtreeRoot == NULL) {
		return false;
	}

	if (subtreeRoot->val == val) {
		return true;
	}

	return contains(val > subtreeRoot->val ? subtreeRoot->right : subtreeRoot->left, val);
}

bool bst::contains(int val) {
	return contains(root, val);
}

bst::Node*& bst::insertPosition(int val, Node*& subtreeRoot) {
	if (subtreeRoot == NULL) {
		return subtreeRoot;
	}

	if (val > subtreeRoot->val) {
		return insertPosition(val, subtreeRoot->right);
	} else {
		return insertPosition(val, subtreeRoot->left);
	}
}

void bst::insert(int val) {
	Node*& pos = insertPosition(val, root);
	if (pos == NULL) {
		Node* newNode = new Node;
		newNode->val = val;
		newNode->left = NULL;
		newNode->right = NULL;
		pos = newNode;
	}
}

