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

struct Interval
{
	int start;
	int end;
};

void insert(Node<Interval>*& root, const Interval& interval)
{
	if (root == nullptr)
	{
		root = new Node<Interval>(interval);
		return;
	}

	if (interval.start + interval.end < root->data.start + root->data.end)
		insert(root->left, interval);
	else
		insert(root->right, interval);
}

bool hasIntersection(const Interval& lhs, const Interval& rhs)
{
	return !(lhs.end < rhs.start || rhs.end < lhs.start);
}

bool hasIntersection(const Node<Interval>* root, const Interval& interval)
{
	if (root == nullptr)
		return true;

	if (!hasIntersection(root->data, interval))
		return false;

	return hasIntersection(root->left, interval) && hasIntersection(root->right, interval);
}

bool maxIntervalHelp(const Node<Interval>* root, const Node<Interval>* curr, Interval& result)
{
	if (curr == nullptr)
		return false;

	if (maxIntervalHelp(root, curr->right, result))
		return true;

	if (hasIntersection(root, curr->data))
	{
		result = curr->data;
		return true;
	}

	return maxIntervalHelp(root, curr->left, result);
}

Interval maxInterval(const Node<Interval>* root)
{
	Interval result = { 0, 0 };
	maxIntervalHelp(root, root, result);
	return result;
}

int main()
{
	Node<Interval>* root = nullptr;
	for (Interval i : { Interval{ 8, 12 }, { 6, 10 }, { 10, 20 }, { 7, 12 }, { 11, 18 }, { 10, 30 } })
		insert(root, i);

	Interval result = maxInterval(root);
	std::cout << result.start << ' ' << result.end << '\n';
}
