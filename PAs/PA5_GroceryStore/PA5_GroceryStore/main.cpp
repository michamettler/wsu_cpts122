#include "Queue.hpp"
#include "TestQueue.hpp"

using std::ifstream;
using std::ios;

// lane names
#define EXPRESS_LANE "EXPRESS"
#define NORMAL_LANE "NORMAL"

// express lane timing constants
#define EXPRESS_MIN_ARRIVAL 1
#define EXPRESS_MAX_ARRIVAL 5

#define EXPRESS_MIN_SERVICE 1
#define EXPRESS_MAX_SERVICE 5

// normal lane timing constants
#define NORMAL_MIN_ARRIVAL 3
#define NORMAL_MAX_ARRIVAL 8

#define NORMAL_MIN_SERVICE 3
#define NORMAL_MAX_SERVICE 8

int getRandomInRange(int min, int max)
{
	return rand() % (max - min + 1) + min;
}

void handleArrival(Queue& lane, const string& laneName, int elapsedTime,
	int& arrivalTime, int& totalTime, int& customerCounter,
	int minArrival, int maxArrival, int minService, int maxService)
{
	if (elapsedTime == arrivalTime)	{ // customer arrives
		int serviceTime = getRandomInRange(minService, maxService);
		totalTime += serviceTime;

		Data newCustomer(customerCounter++, serviceTime, totalTime);
		lane.enqueue(newCustomer);

		// 3.
		cout << "Time " << elapsedTime << ": Customer #" << customerCounter - 1
			<< " arrives " << laneName << " lane" << endl;

		arrivalTime = elapsedTime + getRandomInRange(minArrival, maxArrival);
	}
}

void handleService(Queue& lane, const string& laneName, int elapsedTime,
	int& serviceRemaining, int& totalTime) {

	if (!lane.isEmpty() && serviceRemaining == 0) { // start serving next customer
		serviceRemaining = lane.peek().getServiceTime();
	}

	if (serviceRemaining > 0) {
		serviceRemaining--;

		if (serviceRemaining == 0) { // customer check-out
			Data customer = lane.dequeue();
			totalTime -= customer.getServiceTime();

			// 3.
			cout << "Time " << elapsedTime << ": Customer #"
				<< customer.getCustomerNumber()
				<< " leaves " << laneName << " lane (Total time: "
				<< customer.getTotalTime() << " min)" << endl;
		}
	}
}


int main(void) {
	cout << "Executing Tests.." << endl;
	TestQueue().runAllTests();
	cout << endl;

	int simulationTime;

	cout << "Enter simulation time (min): ";
	cin >> simulationTime;

	if (simulationTime <= 0) {
		cout << "Invalid time!" << endl;
		return 1;
	}

	Queue expressLane;
	Queue normalLane;

	int customerCounter = 1;

	// 1.
	int expressArrivalTime = getRandomInRange(EXPRESS_MIN_ARRIVAL, EXPRESS_MAX_ARRIVAL);
	int normalArrivalTime = getRandomInRange(NORMAL_MIN_ARRIVAL, NORMAL_MAX_ARRIVAL);

	int elapsedTime = 0;

	int expressTotalTime = 0;
	int expressServiceTimeRemaining = 0;

	int normalTotalTime = 0;
	int normalServiceTimeRemaining = 0;

	cout << "\n-- START SIMULATION WITH TIME: " << simulationTime << " MIN --" << endl;
	while (elapsedTime <= simulationTime) { // 5.
		// 2. handle arrivals & processing services

		// express lane
		handleArrival(expressLane, EXPRESS_LANE, elapsedTime,
			expressArrivalTime, expressTotalTime, customerCounter,
			EXPRESS_MIN_ARRIVAL, EXPRESS_MAX_ARRIVAL,
			EXPRESS_MIN_SERVICE, EXPRESS_MAX_SERVICE);
		handleService(expressLane, EXPRESS_LANE, elapsedTime,
			expressServiceTimeRemaining, expressTotalTime);

		// normal lane
		handleArrival(normalLane, NORMAL_LANE, elapsedTime,
			normalArrivalTime, normalTotalTime, customerCounter,
			NORMAL_MIN_ARRIVAL, NORMAL_MAX_ARRIVAL,
			NORMAL_MIN_SERVICE, NORMAL_MAX_SERVICE);
		handleService(normalLane, NORMAL_LANE, elapsedTime,
			normalServiceTimeRemaining, normalTotalTime);

		// 4. print every 10 min
		if (elapsedTime > 0 && elapsedTime % 10 == 0) {
			cout << "\n-- STATUS AT MINUTE " << elapsedTime << " --" << endl;
			cout << "\nEXPRESS LANE:" << endl;
			expressLane.printQueue();
			cout << "\nNORMAL LANE:" << endl;
			normalLane.printQueue();
			cout << endl;
		}

		elapsedTime++;
	}

	return 0;
}