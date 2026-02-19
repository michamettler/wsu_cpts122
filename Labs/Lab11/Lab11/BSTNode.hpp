#pragma once

#include <iostream>
#include <string>

using std::string;

using std::cin;
using std::cout;
using std::endl;

class BSTNode
{
private:
	string data;
	BSTNode* pLeft;
	BSTNode* pRight;
public:
	BSTNode(); // construtor
	BSTNode(const string& newData); // copy constructor
	~BSTNode(); // deconstructor

	string getData() const;
	void setData(const string& newData);

	BSTNode* getPLeft() const;
	void setPLeft(BSTNode* newPLeft);
	BSTNode* getPRight() const;
	void setPRight(BSTNode* newPRight);
};

inline std::ostream& operator<<(std::ostream& lhs, BSTNode& rhs)
{
	lhs << rhs.getData();
	return lhs;
}
