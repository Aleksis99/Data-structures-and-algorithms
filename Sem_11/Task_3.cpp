#include <iostream>

template <class T>
struct Node
{
	T data;
	Node* left;
	Node* right;
	Node(const T& data, Node* left = nullptr, Node* right = nullptr)
		: data(data), left(left), right(right) {};
};

template <class T>
void freeTree(Node<T>* root)
{
	if (root == nullptr)
		return;

	freeTree(root->left);
	freeTree(root->right);
	delete root;
}

bool hasEvenPathToLeaf(const Node<int>* root)
{
	if (root == nullptr || root->data % 2 != 0)
		return false;

	if (root->left == nullptr && root->right == nullptr)
		return true;

	return hasEvenPathToLeaf(root->left) || hasEvenPathToLeaf(root->right);
}

bool hasEvenPaths(const Node<int>* root)
{
	if (root == nullptr || root->data % 2 != 0)
		return false;

	return hasEvenPathToLeaf(root->left) && hasEvenPathToLeaf(root->right);
}

int main()
{
	//       2
	//     4   3
	//    6 8
	Node<int>* root = new Node<int>(2, new Node<int>(4, new Node<int>(6), new Node<int>(8)), new Node<int>(3));
	std::cout << hasEvenPaths(root) << '\n'; // 0: both even leaves are on the left
	freeTree(root);

	//       2
	//     4   10
	//    6 7    12
	root = new Node<int>(2, new Node<int>(4, new Node<int>(6), new Node<int>(7)), new Node<int>(10, nullptr, new Node<int>(12)));
	std::cout << hasEvenPaths(root) << '\n'; // 1: 6 - 4 - 2 - 10 - 12
	freeTree(root);
}
