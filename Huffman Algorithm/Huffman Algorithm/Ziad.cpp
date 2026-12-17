#include <iostream>
using namespace std;

template <typename TYPE>
struct TreeNode
{
	unsigned char ch;
	TYPE freq;
	TreeNode<TYPE>* left, * right;

	TreeNode(TYPE freq)
	{
		ch = 0;
		this->freq = freq;
		left = right = NULL;
	}
};
 // hello people