#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Function Declarations
void showInstructions();
int playGame();
void saveResult(string playerName, int number);
void viewHistory();

int main() {
    int choice;
    string playerName;

    cout << "=============================================\n";
    cout << "        ?? Mind Reader Game ??\n";
    cout << "=============================================\n";
    cout << "Enter your name: ";
    getline(cin, playerName);

    do {
        cout << "\n=========== MENU ===========\n";
        cout << "1. Play Game\n";
        cout << "2. View History\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                showInstructions();
                {
                    int number = playGame();
                    cout << "\n?? " << playerName << ", your number is: " << number << " ??\n";
                    saveResult(playerName, number);
                }
                break;

            case 2:
                viewHistory();
                break;

            case 3:
                cout << "\nThank you for playing, " << playerName << "! ??\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 3);

    return 0;
}

// ---------------- Instructions ----------------
void showInstructions() {
    cout << "\n=============================================\n";
    cout << "Think of a number between 1 and 31\n";
    cout << "I will ask you 5 questions.\n";
    cout << "Answer with (Y)es or (N)o.\n";
    cout << "=============================================\n\n";
}

// ---------------- Play Game Logic ----------------
int playGame() {
    int number = 0;
    char answer;

    // Predefined sets of numbers
    int sets[5][16] = {
        {1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31},
        {2,3,6,7,10,11,14,15,18,19,22,23,26,27,30,31},
        {4,5,6,7,12,13,14,15,20,21,22,23,28,29,30,31},
        {8,9,10,11,12,13,14,15,24,25,26,27,28,29,30,31},
        {16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31}
    };

    for (int i = 0; i < 5; i++) {
        cout << "Set " << i + 1 << ": ";
        for (int j = 0; j < 16; j++) {
            cout << sets[i][j] << " ";
        }
        cout << "\nIs your number in this set? (Y/N): ";
        cin >> answer;

        if (answer == 'Y' || answer == 'y') {
            number += (1 << i); // add binary value
        }
        cout << endl;
    }

    return number;
}

// ---------------- Save Result ----------------
void saveResult(string playerName, int number) {
    ofstream file("mind_reader_history.txt", ios::app);
    if (!file) {
        cout << "Error: Could not open file for writing.\n";
        return;
    }

    file << "Player: " << playerName << " | Number guessed: " << number << endl;
    file.close();
    cout << "Result saved successfully to mind_reader_history.txt ?\n";
}

// ---------------- View History ----------------
void viewHistory() {
    ifstream file("mind_reader_history.txt");
    if (!file) {
        cout << "No history found yet.\n";
        return;
    }

    cout << "\n========== Game History ==========\n";
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
    cout << "==================================\n";
}

