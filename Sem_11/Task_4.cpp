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

template <class T>
bool equal(const Node<T>* lhs, const Node<T>* rhs)
{
	if (lhs == nullptr || rhs == nullptr)
		return lhs == rhs;

	if (lhs->data != rhs->data)
		return false;

	return equal(lhs->left, rhs->left) && equal(lhs->right, rhs->right);
}

template <class T>
bool isSubtree(const Node<T>* tree, const Node<T>* subTree)
{
	if (subTree == nullptr)
		return true;

	if (equal(tree, subTree))
		return true;

	if (tree == nullptr)
		return false;

	return isSubtree(tree->left, subTree) || isSubtree(tree->right, subTree);
}

int main()
{
	//       1
	//     2   3
	//    4 5
	Node<int>* tree = new Node<int>(1, new Node<int>(2, new Node<int>(4), new Node<int>(5)), new Node<int>(3));
	Node<int>* sub = new Node<int>(2, new Node<int>(4), new Node<int>(5));
	Node<int>* notSub = new Node<int>(2, new Node<int>(4));

	std::cout << isSubtree(tree, sub) << '\n';    // 1
	std::cout << isSubtree(tree, notSub) << '\n'; // 0: node 2 in the tree also has the child 5

	freeTree(tree);
	freeTree(sub);
	freeTree(notSub);
}
