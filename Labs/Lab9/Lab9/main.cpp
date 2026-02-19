#include <iostream>  // For std::cerr
#include <string>    // For std::string

#include "BST.hpp"
#include <fstream>
#include <vector>

int main()
{
	const char* filename = "names.txt";
	std::ifstream fin(filename);
	if (!fin) {
		std::cerr << "Failed to open file: " << filename << std::endl;
		return 1;
	}

	std::vector<string> names;
	std::string line;
	while (std::getline(fin, line)) {
		if (line.empty()) continue;
		names.push_back(line);
	}
	fin.close();

	BST* tree = new BST();
	for (const string& name : names) {
		tree->insertNode(name);
	}

	cout << "In-order traversal (names):" << endl; 
	tree->inOrderTraversal();

	delete tree;
	return 0;
}