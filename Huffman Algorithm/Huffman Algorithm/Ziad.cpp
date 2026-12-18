#include <iostream>
using namespace std;

template <typename TYPE>
struct TreeNode
{
	unsigned char ch;
	TYPE freq;
	TreeNode<TYPE>* left, * right;

	TreeNode(TYPE freq, unsigned char ch = 0)
	{
		this->ch = ch;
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
	//constructor
	SortedLinkedList()
	{
		header = NULL;
	}
	//destructor
	~SortedLinkedList()
	{
		LinkedListNode* it = header;
		while (it != NULL)
		{
			LinkedListNode* temp = it;
			it = it->next;
			delete temp;
		}
	}

	void insertsorted(TreeNode<int>* data)
	{
		LinkedListNode* newNode = new LinkedListNode(data);
		// 1->5->NULL                  5->NULL
		if (header == NULL || data->freq < header->treeNode->freq)
		{
			newNode->next = header;
			header = newNode;
			return;
		}
		LinkedListNode* it = header;
		while (it->next != NULL && it->next->treeNode->freq <= data->freq)
		{
			it = it->next;
		}
		newNode->next = it->next;
		it->next = newNode;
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
	SortedLinkedList()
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
