#include <stdio.h>


template <typename TYPE>
struct TreeNode
{
	TYPE data;
	TreeNode<TYPE>* left, * right;

	TreeNode(TYPE data)
	{
		this->data = data;
		left = right = NULL;
	}
};
// constructor the tree node with data