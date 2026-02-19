#include "Menu.hpp"

Menu::Menu()
{
	// nothing
}

Menu::~Menu()
{
	// nothing
}

// ------------------ menu functions ---------------------------

void Menu::displayMenu()
{
	int choice = 0;
	do {
		cout << "\n-- ATTENDANCE MENU --" << endl;
		cout << "1. Import course list" << endl;
		cout << "2. Load master list" << endl;
		cout << "3. Store master list" << endl;
		cout << "4. Mark absences" << endl;
		cout << "6. Generate report" << endl;
		cout << "7. Exit" << endl;
		cout << "-------------------" << endl;
		cout << "Enter your choice: ";

		cin >> choice;
		cin.ignore(1000, '\n'); // clear input buffer

		switch (choice) {
		case 1:
			importCourseList();
			break;
		case 2:
			loadMasterList();
			break;
		case 3:
			storeMasterList();
			break;
		case 4:
			markAbsences();
			break;
		case 6:
			generateReportMenu();
			break;
		case 7:
			exitProgram();
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
		}
	} while (choice != 7);
}

void Menu::importCourseList()
{
	loadRecords("classList.csv", false);
}

void Menu::loadMasterList()
{
	loadRecords("master.csv", true);
}

void Menu::storeMasterList()
{
	saveRecords("master.csv");
}

void Menu::markAbsences()
{
	cout << "\n- Mark Absences -" << endl;

	if (masterList.isEmpty()) {
		cout << "Master list is empty. Please import or load a list first." << endl;
		return;
	}

	cout << "Marking absences for: " << getCurrentDate() << endl << endl;

	Node<Data>* pCur = masterList.peek();

	while (pCur != nullptr) {
		Data student = pCur->getData();

		cout << "Student: " << student.getName() << endl;
		cout << "Was this student absent? (y/n): ";

		char response;
		cin >> response;
		cin.ignore(1000, '\n');

		if (response == 'y') {
			student.addAbsenceDate(getCurrentDate());
			pCur->setData(student);
			cout << "Marked as absent." << endl;
		}
		else {
			cout << "Marked as present." << endl;
		}

		cout << endl;
		pCur = pCur->getNext();
	}

	cout << "Congratulations, all students marked! Time for Coffee." << endl;
}

void Menu::generateReportMenu()
{
	cout << "\n- Generate Report Menu -" << endl;
	cout << "1. Generate report for all students" << endl;
	cout << "2. Generate report for students with absences greater than threshold" << endl;
	cout << "Enter your choice: ";

	int choice;
	cin >> choice;
	cin.ignore(1000, '\n');

	if (choice == 1) {
		// report for all students
		ofstream outfile("report_all_students.txt");

		if (!outfile.is_open()) {
			cout << "Error: Could not create report file." << endl;
			return;
		}

		outfile << "Generated on: " << getCurrentDate() << endl << endl;

		Node<Data>* pCur = masterList.peek();

		while (pCur != nullptr) {
			Data student = pCur->getData();

			outfile << "Name: " << student.getName() << endl;
			outfile << "Total Absences: " << student.getAbsencesNr() << endl;

			stack<string> absences = student.getAbsencesDates();
			if (!absences.empty()) {
				outfile << "Most Recent Absence: " << absences.top() << endl; // top = most recent
			}
			else {
				outfile << "Most Recent Absence: None" << endl;
			}

			outfile << "-------------------------" << endl;

			pCur = pCur->getNext();
		}

		outfile.close();
		cout << "\nReport generated successfully! (report_all_students.txt)" << endl;
	}
	else if (choice == 2) {
		// report by threshold
		cout << "Enter absences threshold: ";
		int threshold;
		cin >> threshold;
		cin.ignore(1000, '\n');

		ofstream outfile("report_threshold.txt");

		if (!outfile.is_open()) {
			cout << "Error: Could not create report file." << endl;
			return;
		}

		outfile << "Generated on: " << getCurrentDate() << endl;

		Node<Data>* pCur = masterList.peek();

		while (pCur != nullptr) {
			Data student = pCur->getData();

			if (student.getAbsencesNr() >= threshold) {
				outfile << "Name: " << student.getName() << endl;
			}

			pCur = pCur->getNext();
		}

		outfile.close();
		cout << "Report generated successfully! (report_threshold.txt)" << endl;
	}
	else {
		cout << "Invalid choice." << endl;
	}
}

void Menu::exitProgram()
{
	cout << "\nExiting program. Goodbye!" << endl;
}

// ---------------------------- private helper functions --------------------------------

void Menu::saveRecords(const string& filename)
{
	ofstream outfile(filename);

	if (!outfile.is_open()) {
		cout << "Error: Could not open file " << filename << " for writing." << endl;
		return;
	}

	cout << "Start storing.." << endl;

	// header
	outfile << ",ID,Name,Email,Units,Program,Level,AbsencesNr,AbsenceDates" << endl;

	Node<Data>* pCur = masterList.peek();

	while (pCur != nullptr) {
		Data student = pCur->getData();

		outfile << student.getRecordNr() << ",";
		outfile << student.getId() << ",";
		outfile << "\"" << student.getName() << "\",";
		outfile << student.getEmail() << ",";

		if (student.getUnits() == 0) {
			outfile << "AU,";
		}
		else {
			outfile << student.getUnits() << ",";
		}

		outfile << student.getProgram() << ",";
		outfile << student.getLevel() << ",";
		outfile << student.getAbsencesNr();

		// reverse stack to get chronological order - for thise use case, it was NOT a good idea to use a stack

		stack<string> tempStack = student.getAbsencesDates(); // by value -> copy (safe to push/pop)
		stack<string> reversedStack;
		
		while (!tempStack.empty()) { // reversing..
			reversedStack.push(tempStack.top());
			tempStack.pop();
		}
		while (!reversedStack.empty()) {
			outfile << "," << reversedStack.top();
			reversedStack.pop();
		}

		outfile << endl;
		pCur = pCur->getNext();
	}

	outfile.close();

	cout << "Successfully stored records!" << endl;
}

void Menu::loadRecords(const string& filename, bool includeAbsences)
{
	ifstream infile(filename);

	if (!infile.is_open()) {
		cout << "Error: Could not open file " << filename << endl;
		return;
	}

	cout << "\nStart loading.." << endl;

	string line;
	int recordCount = 0;

	getline(infile, line);

	while (getline(infile, line)) {
		stringstream ss(line);
		string field;

		field = parseCSVField(ss);
		int recordNr = std::stoi(field);

		field = parseCSVField(ss);
		int id = std::stoi(field);

		string name = parseCSVField(ss);
		string email = parseCSVField(ss);

		field = parseCSVField(ss);
		int units = (field == "AU") ? 0 : std::stoi(field);

		string program = parseCSVField(ss);
		string level = parseCSVField(ss);

		Data newData(recordNr, id, name, email, units, program, level);

		if (includeAbsences) {
			field = parseCSVField(ss);
			if (!field.empty()) {
				int absencesNr = std::stoi(field);

				// absence dates
				while (ss.peek() != EOF && ss.peek() != '\n') {
					string date = parseCSVField(ss);
					if (!date.empty()) {
						newData.addAbsenceDate(date);
					}
				}
				newData.setAbsencesNr(absencesNr);
			}
		}

		masterList.insertAtFront(newData);
	}

	infile.close();
	cout << "Successfully loaded records!" << endl;
}

string Menu::parseCSVField(stringstream& ss) {
	string field;
	char ch;

	while (ss.peek() == ' ') {
		ss.get();
	}

	// quoted field
	if (ss.peek() == '"') {
		ss.get(); // opening quote
		while (ss.get(ch)) {
			if (ch == '"') {
				if (ss.peek() == '"') {
					field += ch;
					ss.get();
				}
				else {
					break;
				}
			}
			else {
				field += ch;
			}
		}
		// delim
		if (ss.peek() == ',') {
			ss.get();
		}
	}
	else {
		// regular field (not quoted)
		getline(ss, field, ',');
	}

	return field;
}

string Menu::getCurrentDate()
{
	// retrieved from stackoverflow - http://stackoverflow.com/questions/997946/howto-get-current-time-and-date-in-c
	time_t t = time(0); // get time now
	struct tm* now = localtime(&t);

	stringstream ss;
	ss << (now->tm_mon + 1) << "/"
		<< now->tm_mday << "/"
		<< (now->tm_year + 1900);

	return ss.str();
}