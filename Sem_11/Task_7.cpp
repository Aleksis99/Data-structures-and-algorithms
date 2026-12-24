#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <tuple>
#include <vector>

struct Node;

struct Edge
{
	uint32_t value;
	char label;
	Node* child;
};

struct Node
{
	std::vector<Edge> children;
};

struct Branch
{
	std::string word;
	uint64_t value;

	bool operator<(const Branch& other) const
	{
		return std::tie(word, value) < std::tie(other.word, other.value);
	}
};

void collectBranches(const Node* node, std::string& word, uint64_t value, std::multiset<Branch>& branches)
{
	if (node->children.empty())
	{
		branches.insert({ word, value });
		return;
	}

	for (const Edge& edge : node->children)
	{
		word.push_back(edge.label);
		collectBranches(edge.child, word, value + edge.value, branches);
		word.pop_back();
	}
}

void commonBranches(const Node* tree, const Node* u, const Node* v, uint64_t k)
{
	std::multiset<Branch> branchesU;
	std::multiset<Branch> branchesV;
	std::string word;
	collectBranches(u, word, 0, branchesU);
	collectBranches(v, word, 0, branchesV);

	for (const Branch& branchU : branchesU)
	{
		if (branchU.value > k)
			continue;

		size_t matches = branchesV.count({ branchU.word, k - branchU.value });
		for (size_t i = 0; i < matches; i++)
		{
			std::cout << branchU.word << '\n';
		}
	}
}


int main()
{
	/*
	            r
	      b/1       b/1
	      x         y
	   c/1  d/2     c/1
	   x1   x2      y1
	*/

	Node r, x, y, x1, x2, y1;
	r.children.push_back({ 1, 'b', &x });
	r.children.push_back({ 1, 'b', &y });
	x.children.push_back({ 1, 'c', &x1 });
	x.children.push_back({ 2, 'd', &x2 });
	y.children.push_back({ 1, 'c', &y1 });

	commonBranches(&r, &x, &y, 2); // c
	commonBranches(&r, &x, &y, 3); // nothing: "d" has no match from y
	commonBranches(&r, &r, &r, 4); // bc, bc, bc, bc (2 branches "bc" from r, paired in 4 ways)
}
