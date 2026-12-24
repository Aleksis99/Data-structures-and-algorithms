#include <iostream>
#include <queue>
#include <vector>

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
T levelSum(std::queue<const Node<T>*>& q)
{
	size_t levelSize = q.size();
	T sum = q.front()->data;

	for (size_t i = 0; i < levelSize; i++)
	{
		const Node<T>* curr = q.front();
		q.pop();

		if (i > 0)
			sum = sum + curr->data;

		if (curr->left != nullptr)
		{
			q.push(curr->left);
		}

		if (curr->right != nullptr)
		{
			q.push(curr->right);
		}
	}

	return sum;
}

template <class T>
bool hasEqualLevelSums(const Node<T>* root)
{
	if (root == nullptr)
		return false;

	std::queue<const Node<T>*> q;
	q.push(root);
	std::vector<T> sums;

	while (!q.empty())
	{
		T sum = levelSum(q);

		for (const T& other : sums)
		{
			if (other == sum)
				return true;
		}

		sums.push_back(sum);
	}

	return false;
}

int main()
{
	//     3
	//   1   2
	Node<int>* root = new Node<int>(3, new Node<int>(1), new Node<int>(2));
	std::cout << hasEqualLevelSums(root) << '\n'; // 1: 3 == 1 + 2
	freeTree(root);

	//     3
	//   1   5
	root = new Node<int>(3, new Node<int>(1), new Node<int>(5));
	std::cout << hasEqualLevelSums(root) << '\n'; // 0
	freeTree(root);
}
