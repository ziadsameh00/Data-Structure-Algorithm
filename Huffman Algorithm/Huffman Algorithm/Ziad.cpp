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
	//CONSTRUCTOR
	SortedLinkedList()
	{
		header = NULL;
	}
	//DESTRUCTOR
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
	TreeNode<int>* removeFirst() {
		if (header == NULL) 
			return NULL;
		//CREATE A POINTER (temp) TO THE FIRST NODE IN THE LINKEDLIST
		LinkedListNode* temp = header;
		TreeNode<int>* minTreeNode = header->treeNode;
		header = header->next;
		delete temp;
		//RETURN THE FIRST NODE WITH THE LOWEST FREQUENCY
		return minTreeNode;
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

void main() 
{

}

