#include "BST.hpp"
#include "Data.hpp"

int main() {
	BST<Data> tree;

	cout << "Current Tree: " << endl;
	tree.print();
    cout << endl << endl;

    ifstream infile("Convert.txt");

    if (!infile.is_open()) {
        cout << "Error opening Convert.txt" << endl;
        return -1;
    }

    cout << "Start encoding..." << endl << endl;

    char ch;
    while (infile.get(ch)) { 
        if (ch == '\n') {
            cout << endl; // new line after new line
        }
        else if (ch == ' ') {
            cout << "   ";  // three spaces after word
        }
        else {
            char upperChar = toupper(ch);
            Data data(upperChar, "");

            BSTNode<Data>* result = tree.search(data);

            if (result != nullptr) { // check if symbol has been found
                cout << result->getData().getMorseCode() << " ";  // space after char
            }
            else {
                cout << "[unknown symbol]" << " ";
            }
        }
    }

    cout << endl << endl << "Finished encoding!" << endl;
    infile.close();

    return 0;	
}