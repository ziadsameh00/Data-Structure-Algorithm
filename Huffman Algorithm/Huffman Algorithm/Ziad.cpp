#include <iostream>  //for input and output (cin, cout)
#include<string>  //to declare string variables
#include<fstream>  //from reading and writing files (ifstream, ofstream)

using namespace std; //to use C++ standard library without using std::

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

	//function to remove the first node in the linked list and return its tree node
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

	//function to insert a new node in the linked list in a sorted way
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
	bool hasOneNode() 
	{
		if (header != NULL && header->next == NULL)
			return true;

		return false;
	}
};

//function to build the huffman tree from the frequency array
TreeNode<int>* buildHuffmanTree(int freq[]) 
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
	while (!l.hasOneNode())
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

//function to generate the codes for each character in the tree
void generateCodes(TreeNode<int>* root, string currentCode, string ArrCodes[]) 
{
	//the tree is empty
	if (root == NULL)  
		return;

	//this node hold an actual character and not a parent node
	if (root->left == NULL && root->right == NULL)
	{
		//if there is a root with no childs
		if (currentCode == "")
			ArrCodes[(unsigned char)root->ch] = "0";
		//if the root has childs
		else
			ArrCodes[(unsigned char)root->ch] = currentCode;
		return; //stops early since we reached a leaf node     *(optional)*
	}

	//recurssion to the left and right childs of the root
	generateCodes(root->left, currentCode + "0", ArrCodes);
	generateCodes(root->right, currentCode + "1", ArrCodes);
}
////to prevent memory leaks when finishing compression and decompression
void deleteTree(TreeNode<int>* root)
{
	if (root == NULL)
		return;
	deleteTree(root->left);
	deleteTree(root->right);
	delete root;
}
//bool function to count the frequency of each character in the file
bool countFreq(string filename, int freq[]) 
{
	//open the file in binary mode
	ifstream inFile(filename, ios::binary);

	//error message if the file is not opened
	if (!inFile.is_open()) 
	{
		cout << "Error: Could not open the file " << filename << endl;
		return false;
	}
	
	//declare ch to read characters from the file and count their frequency
	char ch;
	while (inFile.get(ch)) 
	{
		freq[(unsigned char)ch]++;
	}

	//close the file
	inFile.close();
	return true;
}
bool compressFile(string inputFilename, string outputFilename, int freq[], string ArrCodes[])
{
	ifstream inFile(inputFilename, ios::binary);
	if (!inFile.is_open())
	{
		cout << "Error:Couldnot open input file" << inputFilename << endl;
		return false;
	}
	ofstream outFile(outputFilename, ios::binary);
	if (!outFile.is_open())
	{
		cout << "Error:Could not create output file" << outputFilename << endl;
		inFile.close();
		return false;


	}
	int uniqueCount = 0;
	int totalChars = 0;
	for (int i= 0; i < 256; i++)
	{
		if (freq[i] > 0)
		{
			uniqueCount++;
			totalChars += freq[i];
		}
	}
	outFile.write((char*)&uniqueCount, sizeof(uniqueCount));
	outFile.write((char*)&totalChars, sizeof(totalChars));
	
	for (int i = 0; i < 256; i++)
	{
		if (freq[i] > 0)
		{
			unsigned char ch = (unsigned char)i;
			outFile.write((char*)&ch, sizeof(ch));
			outFile.write((char*)&freq[i], sizeof(freq[i]));
		}
	}
	unsigned char buffer = 0;
	int bitCount = 0;
	char ch;
	while (inFile.get(ch))
	{
		string code = ArrCodes[(unsigned char)ch];
		for (int i = 0; i < code.length(); i++)
		{
			buffer = buffer << 1;
			if (code[i] == '1')
			{
				buffer = buffer | 1;
			}
			bitCount++;
			if (bitCount == 8)
			{
				outFile.write((char*)&buffer, sizeof(buffer));
				buffer = 0;
				bitCount = 0;
			}
		}
	}
	if (bitCount > 0)
	{
		buffer = buffer << (8 - bitCount);
		outFile.write((char*)&buffer, sizeof(buffer));
	}
	inFile.close();
	outFile.close();
	return true;
}

int main() 
{
	return 0;
}