#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

class GroceryTracker {
private:
    map<string, int> itemFrequency;

public:
    GroceryTracker(const string& inputFileName) {
        loadData(inputFileName);
        createBackupFile("frequency.dat");
    }

    void loadData(const string& inputFileName) {
        ifstream inputFile(inputFileName);

        if (!inputFile.is_open()) {
            cout << "ERROR: Could not open " << inputFileName << endl;
            cout << "Make sure the file is in the same folder as the executable.\n";
            return;
        }

        string item;
        while (inputFile >> item) {
            itemFrequency[item]++;
        }

        inputFile.close();
    }

    void createBackupFile(const string& outputFileName) {
        ofstream outFile(outputFileName);

        if (!outFile.is_open()) {
            cout << "ERROR: Could not create " << outputFileName << endl;
            return;
        }

        for (const auto& pair : itemFrequency) {
            outFile << pair.first << " " << pair.second << "\n";
        }

        outFile.close();
    }

    void searchItem() const {
        string item;
        cout << "Enter item to search for: ";
        cin >> item;

        auto it = itemFrequency.find(item);
        if (it != itemFrequency.end()) {
            cout << item << " was purchased " << it->second << " times.\n";
        } else {
            cout << item << " was not found.\n";
        }
    }

    void printAllFrequencies() const {
        for (const auto& pair : itemFrequency) {
            cout << setw(14) << left << pair.first << pair.second << "\n";
        }
    }

    void printHistogram() const {
        for (const auto& pair : itemFrequency) {
            cout << setw(14) << left << pair.first;
            for (int i = 0; i < pair.second; i++) {
                cout << "*";
            }
            cout << "\n";
        }
    }
};

void printMenu() {
    cout << "\n===== Corner Grocer Menu =====\n";
    cout << "1. Search for an item\n";
    cout << "2. Print all item frequencies\n";
    cout << "3. Print histogram\n";
    cout << "4. Exit\n";
    cout << "Enter choice: ";
}

int getValidatedChoice() {
    int choice;
    while (true) {
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number (1-4): ";
        } else if (choice < 1 || choice > 4) {
            cout << "Choice must be 1-4. Try again: ";
        } else {
            return choice;
        }
    }
}

int main() {
    const string inputFileName = "CS210_Project_Three_Input_File.txt";

    GroceryTracker tracker(inputFileName);

    int choice = 0;
    while (choice != 4) {
        printMenu();
        choice = getValidatedChoice();

        switch (choice) {
        case 1:
            tracker.searchItem();
            break;
        case 2:
            tracker.printAllFrequencies();
            break;
        case 3:
            tracker.printHistogram();
            break;
        case 4:
            cout << "Goodbye!\n";
            break;
        }
    }

    return 0;
}
