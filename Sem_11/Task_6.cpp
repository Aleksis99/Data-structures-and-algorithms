#include <iostream>
#include <algorithm>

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

template <class T>
void diameterHelp(const Node<T>* root, int& height, int& diameter)
{
	if (root == nullptr)
		return;

	int leftHeight = 0;
	int leftDiameter = 0;
	diameterHelp(root->left, leftHeight, leftDiameter);
	int rightHeight = 0;
	int rightDiameter = 0;
	diameterHelp(root->right, rightHeight, rightDiameter);

	int currDiameter = leftHeight + rightHeight;
	diameter = std::max(currDiameter, std::max(leftDiameter, rightDiameter));
	height = 1 + std::max(leftHeight, rightHeight);
}

template <class T>
int diameter(const Node<T>* root)
{
	int treeHeight = 0;
	int result = 0;
	diameterHelp(root, treeHeight, result);

	return result;
}


int main()
{
	Node<int>* root = new Node<int>(50);
	Node<int>* n1 = new Node<int>(25);
	Node<int>* n2 = new Node<int>(75);
	Node<int>* n3 = new Node<int>(12);
	Node<int>* n4 = new Node<int>(30);
	Node<int>* n5 = new Node<int>(60);
	Node<int>* n6 = new Node<int>(85);
	Node<int>* n7 = new Node<int>(52);
	Node<int>* n8 = new Node<int>(70);

	root->left = n1;
	root->right = n2;
	n1->left = n3;
	n1->right = n4;
	n2->left = n5;
	n2->right = n6;
	n5->left = n7;
	n5->right = n8;

	std::cout << diameter(root) << '\n'; // 5: 12 - 25 - 50 - 75 - 60 - 52

	freeTree(root);
}
