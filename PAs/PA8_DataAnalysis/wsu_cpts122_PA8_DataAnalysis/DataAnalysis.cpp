#include "DataAnalysis.hpp"

#include <iostream>
#include <sstream>

DataAnalysis::DataAnalysis()
{
    // nothing
}

DataAnalysis::~DataAnalysis()
{
    if (mCsvStream.is_open()) {
        mCsvStream.close();
    }
}

bool DataAnalysis::openFile(const std::string& filename)
{
    mCsvStream.open(filename);

    if (!mCsvStream.is_open()) {
        std::cout << "Failed to open file: " << filename << std::endl;
        return false;
    }

    // header
    std::string header;
    std::getline(mCsvStream, header);

    return true;
}

bool DataAnalysis::readLine(int& units, std::string& type, std::string& transaction)
{
    std::string line;

    if (!std::getline(mCsvStream, line)) {
        return false;
    }

    std::stringstream ss(line);
    std::string unitsStr;

    if (!std::getline(ss, unitsStr, ',')) {
        return false;
    }
    units = std::stoi(unitsStr);

    if (!std::getline(ss, type, ',')) {
        return false;
    }

    if (!std::getline(ss, transaction, ',')) {
        return false;
    }

    return true;
}

void DataAnalysis::insertFieldIntoTree(int units, const std::string& type, const std::string& transaction)
{
    if (transaction == "Sold") {
        mTreeSold.insert(type, units);
    }
    else if (transaction == "Purchased") {
        mTreePurchased.insert(type, units);
    }
}

void DataAnalysis::processAllLines()
{
    int units;
    std::string type;
    std::string transaction;

    std::cout << "Start Processing..." << std::endl << std::endl;

    while (readLine(units, type, transaction)) {
        insertFieldIntoTree(units, type, transaction);
    }

    std::cout << "-- Items Sold --" << std::endl;
    mTreeSold.inOrderTraversal();
    std::cout << std::endl;

    std::cout << "-- Items Purchased --" << std::endl;
    mTreePurchased.inOrderTraversal();
    std::cout << std::endl;
}

void DataAnalysis::printTrends()
{
    std::cout << "-- Data Analysis Trends --" << std::endl << std::endl;

    // sold tree
    TransactionNode& leastSold = mTreeSold.findSmallest();
    TransactionNode& mostSold = mTreeSold.findLargest();

    std::cout << "Least Sold: ";
    leastSold.printData();

    std::cout << "Most Sold: ";
    mostSold.printData();

    std::cout << std::endl;

    // purchased tree
    TransactionNode& leastPurchased = mTreePurchased.findSmallest();
    TransactionNode& mostPurchased = mTreePurchased.findLargest();

    std::cout << "Least Purchased: ";
    leastPurchased.printData();

    std::cout << "Most Purchased: ";
    mostPurchased.printData();

    std::cout << std::endl;
}

void DataAnalysis::runAnalysis()
{
    if (!openFile("data.csv")) {
        std::cout << "Error: Could not open data.csv" << std::endl;
        return;
    }

    processAllLines();
    printTrends();
}