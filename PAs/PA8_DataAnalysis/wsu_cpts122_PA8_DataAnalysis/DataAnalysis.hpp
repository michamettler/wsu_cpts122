#pragma once

#include "BST.hpp"
#include <fstream>
#include <string>
#include <sstream>

class DataAnalysis
{
private:
    BST mTreeSold;
    BST mTreePurchased;
    std::ifstream mCsvStream;

    bool openFile(const std::string& filename);

    bool readLine(int& units, std::string& type, std::string& transaction);

    void processAllLines();

    void insertFieldIntoTree(int units, const std::string& type, const std::string& transaction);

    void printTrends();

public:
    DataAnalysis();
    ~DataAnalysis();

    void runAnalysis();
};

