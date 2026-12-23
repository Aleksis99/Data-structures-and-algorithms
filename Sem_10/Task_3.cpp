#include <iostream>
#include <queue>
#include <vector>
#include <stack>
#include <list>
#include <string>

template <class T>
struct Node
{
	T data;
	Node* left;
	Node* right;
	Node(const T& data, Node* left = nullptr, Node* right = nullptr)
		: data(data), left(left), right(right) {};
};

std::string iterateLevel(std::queue<const Node<char>*>& q, bool& hasNodes)
{
	size_t levelSize = q.size();
	std::string line;

	for (size_t i = 0; i < levelSize; i++)
	{
		const Node<char>* currNode = q.front();
		q.pop();

		if (currNode == nullptr)
		{
			line += ' ';

			q.push(nullptr);
			q.push(nullptr);
		}
		else
		{
			line += currNode->data;

			q.push(currNode->left);
			q.push(currNode->right);

			hasNodes |=  currNode->left != nullptr
				|| currNode->right != nullptr;
		}
	}

	return line;
}

void printText(const Node<char>* root)
{
	if (root == nullptr)
		return;

	std::queue<const Node<char>*> q;
	q.push(root);
	bool hasNodes = true;

	while (hasNodes)
	{
		hasNodes = false;
		std::string line = iterateLevel(q, hasNodes);

		std::cout << line << std::endl;
	}
}

int main()
{
	Node<char>* root = new Node<char>('I');

	root->left = new Node<char>('a');
	root->right = new Node<char>('m');

	root->left->left = new Node<char>('g');
	root->left->right = new Node<char>('o');
	root->right->left = new Node<char>('o');
	root->right->right = new Node<char>('d');

	root->left->left->left = new Node<char>('a');
	root->left->left->right = new Node<char>('t');
	root->left->right->right = new Node<char>('s');
	root->right->left->left = new Node<char>('o');
	root->right->left->right = new Node<char>('l');
	root->right->right->left = new Node<char>('v');
	root->right->right->right = new Node<char>('i');

	root->left->left->left->left = new Node<char>('n');
	root->left->left->left->right = new Node<char>('g');
	root->left->left->right->right = new Node<char>('p');
	root->left->right->right->left = new Node<char>('r');
	root->left->right->right->right = new Node<char>('o');
	root->right->left->left->left = new Node<char>('b');
	root->right->left->left->right = new Node<char>('l');
	root->right->left->right->left = new Node<char>('e');
	root->right->left->right->right = new Node<char>('m');

	root->left->left->left->left->left = new Node<char>('s');
	root->left->left->left->right->right = new Node<char>('!');

	printText(root);
}
