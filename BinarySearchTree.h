#ifndef BST_H_
#define BST_H_

class bst {
private:
	struct Node {
		int val;
		Node* left;
		Node* right;
	};

	Node* root;
	void deleteSubtree(Node* subtree);
	bool contains(Node* subtree, int val);
	Node*& insertPosition(int val, Node*& subtreeRoot);

public:
	bst();
	~bst();
	bool contains(int val);
	void insert(int val);
};
#endif
