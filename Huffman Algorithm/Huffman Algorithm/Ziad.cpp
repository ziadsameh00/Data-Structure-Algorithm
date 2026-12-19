#include <iostream>
#include<string>

using namespace std;

template <typename TYPE>
struct TreeNode
{
	//unsigned char makes the char to take values from 0 to 255 without any negative values
	unsigned char ch;
	TYPE freq;
	TreeNode<TYPE>* left, * right;

	//constructor
	TreeNode(TYPE freq, unsigned char ch = 0)
	{
		this->ch = ch;  // ADDING (THIS) TO AVOID SAME NAME IN THE TREE
		this->freq = freq;
		left = right = NULL;
	}
};

struct LinkedListNode   // GIVING ADDRESS OF THE TREE NODE TO THE LINKED LIST NODE
{
	TreeNode<int>* treeNode;
	LinkedListNode* next;

	//constructor
	LinkedListNode(TreeNode<int>* treeNode)
	{
		this->treeNode = treeNode;
		next = NULL;
	}
};

class SortedLinkedList  // NAME OF THE CLASS 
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

	TreeNode<int>* removeFirst() 
	{
		if (header == NULL) 
			return NULL;

		// create a pointer (temp) to the first node in the linkedlist
		LinkedListNode* temp = header;
		TreeNode<int>* minTreeNode = header->treeNode;
		header = header->next;
		delete temp;

		//return the first one with the lowest frequency
		return minTreeNode;
	}

	void insertsorted(TreeNode<int>* data)
	{
		LinkedListNode* newNode = new LinkedListNode(data);
		// 1->5->NULL                  5->NULL
		if (header == NULL || data->freq <= header->treeNode->freq)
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

	//if the linked list is empty
	//NULL
	bool isEmpty()
	{
		if (header == NULL)
			return true;

		return false;
	}

	//if the the linked list has only one node
	//1->NULL
	bool HasOneNode() 
	{
		if (header != NULL && header->next == NULL)
			return true;

		return false;
	}
};

TreeNode<int>* BuildHuffmanTree(int freq[]) 
{
	SortedLinkedList l;

	for (int i = 0; i < 256; i++) 
	{
		if (freq[i] > 0) 
		{
			TreeNode<int>* leaf = new TreeNode<int>(freq[i], (unsigned char)i);
			l.insertsorted(leaf);
		}
	}

	//case 1 if the file is empty
	if (l.isEmpty())
	{
		return NULL;
	}

	//case 2 if the file has only one character
	while (!l.HasOneNode())
	{
		TreeNode<int>* left = l.removeFirst();
		TreeNode<int>* right = l.removeFirst();

		//create a new parent node with the sum of the freq of the two nodes
		TreeNode<int>* parent = new TreeNode<int>(left->freq + right->freq);
		parent->left = left;
		parent->right = right;

		l.insertsorted(parent);
	}

	//return the root of the tree
	return l.removeFirst();  
}

void generateCodes(TreeNode<int>* root, string currentCode, string codes[]) 
{
	//the tree is empty
	if (root == NULL)
		return;

	//if there is a root with no childs
	if (currentCode == "")
		codes[root->ch] = "0";
	//if the root has childs
	else
		codes[root->ch] = currentCode;

	//recurssion to the left and right childs of the root
	generateCodes(root->left, currentCode + "0", codes);
	generateCodes(root->right, currentCode + "1", codes);
}

void main() 
{
	
}

