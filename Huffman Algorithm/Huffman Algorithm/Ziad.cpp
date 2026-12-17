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
struct LinkedListNode
{
	TreeNode<int>* treeNode;
	LinkedListNode* next;
	LinkedListNode(TreeNode<int>* treeNode)
	{
		this->treeNode = treeNode;
		next = NULL;
	}
};
class SortedLinkedList
{
	LinkedListNode* header;
public:
	Sorted LinkedList()
	{
		header = NULL;
	}
	void insertsorted(TreeNode<int>* data)
	{
		LinkedListNode* newNode = new LinkedListNode(data);
		if (header == NULL || data->freq < header->treeNode->freq)
		{
			newNode->next = header;
			header = newNode;
			return;
		}
		LinkedListNode* it = header;
		while (it->next != NULL && it->next->treeNode->freq < data->freq)
		{
			it = it->next;
		}
		newNode->next = it->next;
		it->next = newNode;
	}
};
