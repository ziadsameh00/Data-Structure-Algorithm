#include <iostream>  //for input and output (cin, cout)
#include<string>  //to declare string variables
#include<fstream>  //from reading and writing files (ifstream, ofstream)
#include<cstdio>  //for remove() which deletes the temporary files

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

//we took the theoretical part to make this function from youtube video but we wrote the code by ourselves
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

// to prevent memory leaks after finishing compression and decompression
void deleteTree(TreeNode<int>* root)
{
	if (root == NULL)
		return;
	deleteTree(root->left);
	deleteTree(root->right);
	delete root;
}

//based on AI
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

//based on AI
//true if the compress goes successfully, false if it fails
bool compressFile(string inputFilename, string outputFilename, int freq[], string ArrCodes[])
{
	//scan the file and count the frequency of each character
	ifstream inFile(inputFilename, ios::binary);
	if (!inFile.is_open())
	{
		cout << "Error: Could not open the file " << inputFilename << endl;
		return false;
	}

	//open a new file to write the compressed data
	ofstream codFile(outputFilename + ".cod", ios::binary);
	ofstream comFile(outputFilename + ".com", ios::binary);
	if (!codFile.is_open() || !comFile.is_open())
	{
		cout << "Error: Could not create .cod or .com file " << endl;
		inFile.close();
		codFile.close();
		comFile.close();
		return false;
	}

	int uniqueCount = 0;
	int totalCount = 0;
	//count unique char and total char in the file
	for (int i = 0; i < 256; i++)
	{
		if (freq[i] > 0)
		{
			uniqueCount++;
			totalCount += freq[i];
		}
	}

	codFile.write((char*)&uniqueCount, sizeof(uniqueCount));
	codFile.write((char*)&totalCount, sizeof(totalCount));

	//write each char and its freq to the .cod file
	for (int i = 0; i < 256; i++)
	{
		if (freq[i] > 0)
		{
			unsigned char ch = (unsigned char)i;
			codFile.write((char*)&ch, sizeof(ch));
			codFile.write((char*)&freq[i], sizeof(freq[i]));
		}
	}

	unsigned char buffer = 0;
	int bitCount = 0;
	char ch;

	//read each char from input and make huffmantree
	while (inFile.get(ch))
	{
		string code = ArrCodes[(unsigned char)ch];

		for (int i = 0; i < code.length(); i++)
		{
			//shift left and add the curr bit
			buffer = buffer << 1;
			if (code[i] == '1')
				buffer = buffer | 1;

			bitCount++;

			//write the byte to .com when the 8 bits are collected
			if (bitCount == 8)
			{
				comFile.write((char*)&buffer, sizeof(buffer));
				buffer = 0;
				bitCount = 0;
			}
		}
	}

	//padding when does not complete 8 bits 
	if (bitCount > 0)
	{
		buffer = buffer << (8 - bitCount);
		comFile.write((char*)&buffer, sizeof(buffer));
	}

	//close all files
	inFile.close();
	codFile.close();
	comFile.close();
	return true;

}

//based on AI
bool decompressFile(string inputFilename, string outputFilename)
{
	//open the .cod and .com files
	ifstream codFile(inputFilename + ".cod", ios::binary);
	ifstream comFile(inputFilename + ".com", ios::binary);
	if (!codFile.is_open() || !comFile.is_open())
	{
		cout << "Error: Could not open .cod or .com file for " << inputFilename << endl;
		codFile.close();
		comFile.close();
		return false;
	}
	//create the output file
	ofstream outFile(outputFilename, ios::binary);
	if (!outFile.is_open())
	{
		cout << "Error: Could not create output file " << outputFilename << endl;
		codFile.close();
		comFile.close();
		outFile.close();
		return false;
	}
	
	int uniqueCount = 0;
	int totalCount = 0;
	codFile.read((char*)&uniqueCount, sizeof(uniqueCount));
	codFile.read((char*)&totalCount, sizeof(totalCount));

	if (totalCount == 0)
	{
		codFile.close();
		comFile.close();
		outFile.close();
		return true;
	}

	int freq[256] = { 0 };
	//read each character and its freq into the array
	for (int i = 0; i < uniqueCount; i++)
	{
		unsigned char ch;
		int count;
		codFile.read((char*)&ch, sizeof(ch));
		codFile.read((char*)&count, sizeof(count));
		freq[ch] = count;
	}
	//rebuild the huffman tree
	TreeNode<int>* root = buildHuffmanTree(freq);

	if (root == NULL)
	{
		codFile.close();
		comFile.close();
		outFile.close();
		return false;
	}

	TreeNode<int>* curr = root;
	int decodedChars = 0;
	char byte;
	//read compressed bytes one by one until all characters are decoded
	while (decodedChars < totalCount && comFile.get(byte))
	{
		unsigned char uByte = (unsigned char)byte;
		//read each bit from the left to right
		for (int i = 7; i >= 0; i--)
		{
			int bit = (uByte >> i) & 1;
			//if the file only contains one character
			if (root->left == NULL && root->right == NULL)
			{
				outFile.put((char)root->ch);
				decodedChars++;
			}
			else
			{
				//move left on 0, right on 1
				if (bit == 0)
					curr = curr->left;
				else
					curr = curr->right;

				if (curr != NULL && curr->left == NULL && curr->right == NULL)
				{
					outFile.put((char)curr->ch);
					decodedChars++;
					curr = root;
				}
			}

			if (decodedChars == totalCount)
			{
				break;
			}
		}
	}
	//free tree memory and remove all files
	deleteTree(root);
	codFile.close();
	comFile.close();
	outFile.close();
	return true;
}

//based on AI
long long getFileSize(const string& filename)
{
	ifstream f(filename, ios::binary | ios::ate);

	if (!f.is_open())
		return -1;

	long long size = (long long)f.tellg();
	f.close();
	return size;
}

//based on AI
void copyFile(const string& src, const string& dst)
{
	ifstream in(src, ios::binary);
	ofstream out(dst, ios::binary);

	if (in.is_open() && out.is_open())
	{
		out << in.rdbuf();
	}
	in.close();
	out.close();
}

//based on AI
void appendFile(ofstream& out, const string& name)
{
	ifstream in(name, ios::binary);
	if (in.is_open())
	{
		out << in.rdbuf();
	}
	in.close();
}

//copy paste from AI
//function to compress a file recursively based on the number of rounds
bool compressRecursive(const string& input)
{
	//get the original size of the file
	long long originalSize = getFileSize(input);
	//if the file is empty or doesn't exist
	if (originalSize < 0)
	{
		cout << "Error: could not open " << input << endl;
		return false;
	}
	//initialize the maximum number of rounds to 5
	const int maxRounds = 5;
	//initialize the previous size to the original size
	long long prevSize = getFileSize(input);
	//if the file is empty or doesn't exist
	if (prevSize == -1)
	{
		cout << "Error : could not open " << input << endl;
		return false;
	}
	
	string prev = input;
	int rounds = 0;
	//loop through the rounds of compression
	for (int r = 1; r <= maxRounds; r++)
	{
		int freq[256] = { 0 };
		//count the frequency of each character in the previous file
		if (!countFreq(prev, freq))
			return false;
		//build the huffman tree from the frequency array
		TreeNode<int>* root = buildHuffmanTree(freq);
		string ArrCodes[256];
		generateCodes(root, "", ArrCodes);

		string tempBase = input + "_temp_round_" + to_string(r);
		bool ok = compressFile(prev, tempBase, freq, ArrCodes);
		deleteTree(root);
		//if the compression failed
		if (!ok)
			return false;

		long long newSize = getFileSize(tempBase + ".com") + getFileSize(tempBase + ".cod");
		//if the new size is greater than or equal to the previous size, stop the compression
		if (newSize >= prevSize)
		{
			remove((tempBase + ".com").c_str());
			remove((tempBase + ".cod").c_str());
			break;
		}

		rounds = r;
		prev = tempBase + ".com";
		prevSize = getFileSize(prev);
	}
	//create the final .cod file that contains the number of rounds
	ofstream cod(input + ".cod", ios::binary);
	if (!cod.is_open())
	{
		cout << "Error: Could not create .cod file for " << input << endl;
		return false;
	}
	cod.write((char*)&rounds, sizeof(rounds));
	//append the temporary .cod files to the final .cod file
	for (int r = 1; r <= rounds; r++)
	{
		appendFile(cod, input + "_temp_round_" + to_string(r) + ".cod");
	}

	cod.close();
	//copy the last compressed .com file to the final .com file
	copyFile(prev, input + ".com");
	//loop to remove the extra files 
	for (int r = 1; r <= rounds; r++)
	{
		remove((input + "_temp_round_" + to_string(r) + ".com").c_str());
		remove((input + "_temp_round_" + to_string(r) + ".cod").c_str());
	}

	cout << "Compression completed in " << rounds << endl;
	return true;
}

//copy paste from AI
//function to decompress a file recursively based on the number of rounds stored in the .cod file
bool decompressRecursive(const string& inputArg)
{
	string base = inputArg;
	//condition to check if the filename contains .com to remove it
	if (base.size() > 4 && base.substr(base.size() - 4) == ".com")
		base = base.substr(0, base.size() - 4);
	
	string codName = base + ".cod";
	string comName = base + ".com";
	
	ifstream cod(codName, ios::binary);
	if (!cod.is_open()) {
		cout << "Error:could not open" << codName << endl;
		return false;

	}
	int rounds = 0;
	cod.read((char*)&rounds, sizeof(rounds));
	//condition to check if there is an error in the rounds number 
	if (!cod || rounds < 0 || rounds > 5) {

		cout << "Error: corrupted .cod header" << endl;
		cod.close();
		return false;
	}
	
	if (rounds == 0) {
		cod.close();
		copyFile(comName, base);
		cout << "decompressed ( 0 rounds ) -->" << base << endl;
		return true;

	}
	//Split the main .cod file into separate temp .cod files for each round
	for (int r = 1; r <= rounds; r++) 
	{
		//read how many characters are in the round's table
		int uniqcount = 0;
		cod.read((char*)&uniqcount, sizeof(uniqcount));

		ofstream tmpCod(base + ".dtmp" + to_string(r) + ".cod", ios::binary);
		tmpCod.write((char*)&uniqcount, sizeof(uniqcount));
		//copy each character and its frequency into the temp file 
		for (int i = 0; i < uniqcount; i++) {
			unsigned char ch;
			int freq;
			cod.read((char*)&ch, sizeof(ch));
			cod.read((char*)&freq, sizeof(freq));
			tmpCod.write((char*)&ch, sizeof(ch));
			tmpCod.write((char*)&freq, sizeof(freq));
		}
		tmpCod.close();
	}
	cod.close();

	string current = comName;
	//loop backwards from the last round down to round 1
	for (int r = rounds; r >= 1; r--) 
	{

		string tempBase = base + ".dtmp" + to_string(r);
		copyFile(current, tempBase + ".com");
		string nextOut;
		//use original name on last step if not use temp name
		if (r == 1)
			nextOut = base;
		else
			nextOut = base + ".dstep" + to_string(r - 1);

		bool ok = decompressFile(tempBase, nextOut);
		// delete old step files for this round 
		remove((tempBase + ".com").c_str());
		remove((tempBase + ".cod").c_str());
		//delete old step file and keep the original
		if (r < rounds)
			remove(current.c_str());
		//stop if the decompression failed
		if (!ok)
			return false;
		//move to the new output file
		current = nextOut;
	}
	cout << "Decompressed (" << rounds << " rounds) --> " << base << endl;
	return true;
}

//main function copy paste from AI
//to use CLI (command line interface)
int main(int argc, char* argv[])
{
	string mode;
	string fileName;

	if (argc >= 3)
	{
		mode = argv[1];
		fileName = argv[2];
	}
	else
	{
		cout << "Enter mode (-c, -d, -rc, -rd): ";
		cin >> mode;
		cout << "Enter file name: ";
		getline(cin >> ws, fileName);
	}

	bool success = false;

	//-c for compress, -d for decompress, -rc for recursive compress, -rd for recursive decompress
	if (mode == "-c")
	{
		int freq[256] = { 0 };
		if (countFreq(fileName, freq))
		{
			TreeNode<int>* root = buildHuffmanTree(freq);
			string ArrCodes[256];
			generateCodes(root, "", ArrCodes);
			success = compressFile(fileName, fileName, freq, ArrCodes);
			deleteTree(root);
		}
	}
	else if (mode == "-d")
	{
		string base = fileName;
		if (base.size() > 4 && base.substr(base.size() - 4) == ".com")
			base = base.substr(0, base.size() - 4);

		success = decompressFile(base, base);
	}
	else if (mode == "-rc")
	{
		success = compressRecursive(fileName);
	}
	else if (mode == "-rd")
	{
		success = decompressRecursive(fileName);
	}
	else
	{
		cout << "Error: Invalid mode. Use -c, -d, -rc, or -rd." << endl;
		return 1;
	}

	if (!success)
	{
		cout << "Operation failed." << endl;
		return 1;
	}

	cout << "Operation completed successfully." << endl;
	return 0;
}