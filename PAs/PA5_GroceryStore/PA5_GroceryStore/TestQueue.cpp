#include "TestQueue.hpp"
#include <iostream>

void TestQueue::testEnqueueEmptyQueue() {
    Queue testQueue;

    Data customer(1, 5, 5);
    bool success = testQueue.enqueue(customer);
    
    if (success && !testQueue.isEmpty()) {
        cout << "Test enqueue empty successfully!" << endl;
    }
    else {
        cout << "Test enqueue empty failed!" << endl;
    }
}

void TestQueue::testEnqueueOneNode() {
    Queue testQueue;

    Data customer1(1, 5, 5);
    bool success1 = testQueue.enqueue(customer1);

    Data customer2(2, 6, 6);
    bool success2 = testQueue.enqueue(customer2);

    if (success1 && success2 && !testQueue.isEmpty()) {
        cout << "Test enqueue one node successfully!" << endl;
    }
    else {
        cout << "Test enqueue one node failed!" << endl;
    }
}

void TestQueue::testDequeueOneNode() {
    Queue testQueue;

    Data customer(1, 5, 5);
    testQueue.enqueue(customer);

    Data dequeued = testQueue.dequeue();

    if (dequeued.getCustomerNumber() == 1 &&
        dequeued.getServiceTime() == 5 &&
        dequeued.getTotalTime() == 5 && testQueue.isEmpty()) {
        cout << "Test dequeue one node successfully!" << endl;
    }
    else {
        cout << "Test dequeue one node failed!" << endl;
    }
}

void TestQueue::testDequeueTwoNodes() {
    Queue testQueue;

    Data customer1(1, 3, 3);
    Data customer2(2, 4, 7);
    testQueue.enqueue(customer1);
    testQueue.enqueue(customer2);

    Data dequeued1 = testQueue.dequeue();

    bool success = false;

    if (dequeued1.getCustomerNumber() == 1 && !testQueue.isEmpty()) {
        success = true;
    }

    Data dequeued2 = testQueue.dequeue();

    if (success && dequeued2.getCustomerNumber() == 2 && testQueue.isEmpty()) {
        cout << "Test dequeue two nodes successfully!" << endl;
    }
    else {
        cout << "Test dequeue two nodes failed!" << endl;
    }
}

void TestQueue::testSimulation24Hours() {
    Queue testQueue;

    int customersProcessed = 0;

    for (int i = 1; i <= 1000; i++) { // add 1000 customers
        Data customer(i, 5, i * 5);
        testQueue.enqueue(customer);
    }

    for (int i = 1; i <= 1000; i++) { // remove 1000 customers
        if (!testQueue.isEmpty()) {
            testQueue.dequeue();
            customersProcessed++;
        }
    }

    if (customersProcessed == 1000 && testQueue.isEmpty()) {
        cout << "Stress test successfully!" << endl;
    }
    else {
        cout << "Stress test failed!" << endl;
    }
}

void TestQueue::runAllTests()
{
    testEnqueueEmptyQueue();
    testEnqueueOneNode();
    testDequeueOneNode();
    testDequeueTwoNodes();
    testSimulation24Hours();
}