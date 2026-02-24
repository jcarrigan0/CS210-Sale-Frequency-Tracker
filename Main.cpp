/* Name: Justin Carrigan
   Class: CS 210
   Date: 2-16-2026
   Program Info: This program is a grocery item frequency tracker. It takes the input from a file and
   gives the user options to either search for specific items, view the frequency of all items via numeric value, 
   or view the frequency of all items via histogram. The program also outputs a file with the numeric frequencys of
   each item shown.
 */

#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include "SaleFrequencyTracker.h"

using namespace std;

const int MENU_WIDTH = 58; // Global menu width constant

// Functions
void displayMenu();
int getMenuChoice();

int main() {
	const string inputFile = "CS210_Project_Three_Input_File.txt";

	SaleFrequencyTracker tracker; // Load data into map
	if (!tracker.LoadFile(inputFile)) {
		cout << "Error: Could not load sales file.\n";
		return 1;
	}
	if (!tracker.WriteFrequencyFile("frequency.dat")) { // Create frequency.dat
		cout << "Error: Could not write frequency.dat\n";
		return 1;
	}

	while (true) { // Menu loop
		string item;
		displayMenu();
		int choice = getMenuChoice();
		
		if (choice == 1) {
			cout << "Enter Item name: ";
			cin >> item;
			cout << string(MENU_WIDTH, '-') << endl;
			cout << item << " : " << tracker.GetFrequency(item) << endl;
		}
		else if (choice == 2) {
			tracker.PrintNumericFrequency();
			cout << endl;
		}
		else if (choice == 3) {
			tracker.PrintHistogram();
			cout << endl;
		}
		else if (choice == 4) {
			cout << "Exiting program" << endl;
			break;
		}
	}
	return 0;
}

//Function Definitions
void displayMenu() { // Simple menu display
	int MENU_WIDTH2 = (MENU_WIDTH - 6) / 2;

	cout << string(MENU_WIDTH, '-') << endl // Following lines display a menu
		<< string(MENU_WIDTH2, '-') << " MENU " << string(MENU_WIDTH2, '-') << endl
		<< string(MENU_WIDTH, '-') << endl
		<< "Option 1 - Search for an item\n"
		<< "Option 2 - Print item frequency list with numeric values\n"
		<< "Option 3 - Print item frequency list histogram\n"
		<< "Option 4 - Exit program\n"
		<< string(MENU_WIDTH, '-') << endl;
}
int getMenuChoice() {
	int choice;
	while (true) {
		cout << "Enter choice (1-4): ";
		if (cin >> choice && choice >= 1 && choice <= 4) {
			cout << string(MENU_WIDTH, '-') << endl;
			return choice;
		}
		cout << "Invalid input. Try again.\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}