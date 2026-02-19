#include <iostream>
#include <string>

#include "BST.hpp"
#include <fstream>
#include <vector>
#include <sstream>

string vectorToString(const std::vector<int>& arr, int start, int end) {
	string s = "";
	for (int i = start; i < end; i++) {
		s += std::to_string(arr[i]);
		if (i < end - 1) {
			s += ",";
		}
	}
	return s;
}

std::vector<int> stringToVector(const string& s) {
	std::vector<int> result;
	std::stringstream ss(s);
	string token;
	while (getline(ss, token, ',')) {
		int num = std::stoi(token);
		result.push_back(num);
	}
	return result;
}

std::vector<int> merge(const std::vector<int>& left, const std::vector<int>& right) {
	std::vector<int> result;
	int i = 0, j = 0;

	while (i < left.size() && j < right.size()) {
		if (left[i] <= right[j]) {
			result.push_back(left[i]);
			i++;
		}
		else {
			result.push_back(right[j]);
			j++;
		}
	}

	while (i < left.size()) {
		result.push_back(left[i]);
		i++;
	}
	while (j < right.size()) {
		result.push_back(right[j]);
		j++;
	}

	return result;
}

BSTNode* mergeSort(const std::vector<int>& arr) {
	BSTNode* pCur = new BSTNode();

	if (arr.size() <= 1) { // base case
		string s = vectorToString(arr, 0, arr.size());
		pCur->setData(s);
		return pCur;
	}

	string fullString = vectorToString(arr, 0, arr.size());
	pCur->setData(fullString);

	int mid = arr.size() / 2;

	std::vector<int> leftVec;
	for (int i = 0; i < mid; i++) {
		leftVec.push_back(arr[i]);
	}

	std::vector<int> rightVec;
	for (int i = mid; i < arr.size(); i++) {
		rightVec.push_back(arr[i]);
	}

	// sort both halves
	BSTNode* pLeft = mergeSort(leftVec);
	BSTNode* pRight = mergeSort(rightVec);

	pCur->setPLeft(pLeft);
	pCur->setPRight(pRight);

	// merge sorted halves
	std::vector<int> leftSorted = stringToVector(pLeft->getData());
	std::vector<int> rightSorted = stringToVector(pRight->getData());
	std::vector<int> merged = merge(leftSorted, rightSorted);

	// update cur
	string mergedString = vectorToString(merged, 0, merged.size());
	pCur->setData(mergedString);

	return pCur;
}

int main()
{
	BST tree;
	std::vector<int> arr = { 24, 8, 11, 64, 12, 2 };

	BSTNode* root = mergeSort(arr);

	cout << "Sorted: " << root->getData();

}