#pragma once
#include "Queue.hpp"

class TestQueue
{
public:
    // Run all test cases
    void runAllTests();

    // Individual test cases
    void testEnqueueEmptyQueue();
    void testEnqueueOneNode();
    void testDequeueOneNode();
    void testDequeueTwoNodes();
    void testSimulation24Hours();
};
