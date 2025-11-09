// Preprocessor directives
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

// Declare namespace
using namespace std;

// Declare constants
const int COLS = 10;
const int ROWS = 2;

// Print menu
void menu() {
	cout << string(64, '-') + "\n";
	cout << "Please select from the followng options:\n";
	cout << "    a. Print Employees\n";
	cout << "    b. Save Employee to a File\n";
	cout << "    c. Hire Employee\n";
	cout << "    d. Fire Employee\n";
    cout << "    e. Quit\n";
    cout << string(64, '-') + "\n";
    cout << "Selection: ";
}

// Search for an employee or empty slot in an array
int searchPosition(string emp[][COLS], string search_term) {
    for (int i = 0; i < COLS; ++i) {
        if (emp[0][i] == search_term) {
            return i;
        }
    }
    return -1;
}

// Print all employees
void printEmployees(string emp[ROWS][COLS]) {
	// Declare constants
    const int WIDTH_L = 24,
		      WIDTH_R = 24;

	// Display header information
    cout << "\nEmployee Information\n";
	cout << string(64, '-') + "\n";
    cout << left << setw(WIDTH_L) << "    Employee Name" << right << setw(WIDTH_R) << "Employee Status\n";
    cout << left << setw(WIDTH_L) << "    " + string((WIDTH_L - 4), '-') << right << setw(WIDTH_R) << string(WIDTH_R, '-') << "\n";

    // Display employee data
    for (int i = 0; i < COLS; ++i) {
        if (emp[0][i] != "") { // Skip empty entries
            cout << left << setw(WIDTH_L) << "    " + emp[0][i] << right << setw(WIDTH_R) << emp[1][i] << "\n";
        }
    }
}

// Load employee data from an input file
int loadEmployees(string emp[ROWS][COLS], int& count) {
    // Declare variables
    string file_name = "",
           line = "";

    // Get input file name from user
    cout << "Please enter the name of the file to load employees from: ";
    getline(cin, file_name);
    ifstream file_in(file_name);
    count = -1;

	// Check if file opened successfully
    if (!file_in) {
        cerr << "Error opening file: " << file_name << "\nPlease try again\n\n";
        return -1;
	}

    // Read employee data from file then close the file
    while (getline(file_in, line) && ++count < COLS) {
        emp[0][count] = line;
        if (getline(file_in, line)) {
            emp[1][count] = line;
        }
    }

    file_in.close();
    return 0;
}

// Write the employees to an output file
void saveEmployees(const string emp[ROWS][COLS]) {
    // Declare variables
    string file_name = "";

    // Get input file name from user
    cout << "\nPlease enter the name of the file to export employee data to: ";
    getline(cin, file_name);
    ofstream file_out(file_name);

	// Write employee data to file then close the file
    for (int i = 0; i < COLS; ++i) {
        file_out << emp[0][i] << "\n" << emp[1][i] << "\n";
    }

    file_out.close();
}

// Add a new employee
void hireEmployee(string emp[ROWS][COLS]) {
	// Declare variables
    string emp_name = "",
           emp_role = "";
    
    // Get the position of an empty slot (if it exists)
    int pos = searchPosition(emp, emp_name);

	// If an empty slot is found, get new employee details from user and add the employee to the array
    if (pos != -1) {
        cout << "\nEnter new employee name: ";
        getline(cin, emp_name);
        cout << "Enter role for " << emp_name << ": ";
        getline(cin, emp_role);
        for (char& c : emp_role) c = tolower(c); // Ensure that the role is in lowercase (expected format)

        emp[0][pos] = emp_name;
        emp[1][pos] = emp_role;

        cout << "\n" << emp_name << " has been added at position " << pos << ".\n";
    }
    else {
        cout << "\nNo empty slot available to add a new employee.\n";
    }
}

// Remove an existing employee
void fireEmployee(string emp[ROWS][COLS]) {
    // Get the employee to remove from the user
    string emp_name;
    cout << "\nEnter the name of the employee to fire: ";
    getline(cin, emp_name);

	// Get the position of the employee to remove
    int pos = searchPosition(emp, emp_name);

    if (pos != -1) {
        emp[0][pos] = "";
        emp[1][pos] = "";
        cout << "\n" << emp_name << " has been let go.\n";
    }
    else {
        cout << "\nEmployee not found.\n";
    }
}

// Helper function to determine wage based on employee type
double getWage(string emp_type) {
    // Declare constants
    const double WAGE_SALARY = 4200.00,
                 WAGE_HOURLY = 3800.00,
                 WAGE_PART_TIME = 1600.00;

	// Determine wage based on employee type
    if (emp_type == "salary") {
        return WAGE_SALARY;
    }
    else if (emp_type == "hourly") {
        return WAGE_HOURLY;
    }
    else if (emp_type == "part-time") {
        return WAGE_PART_TIME;
    }
    else {
        return 0.0; // Unknown status
    }
}

// Display wages for each employee and total company wage expense
void displayWages(const string emp[ROWS][COLS]) {
    // Declare constants
    const int WIDTH_L = 24,
              WIDTH_R = 24;

	// Declare variables
	double wage_total = 0.0;

	// Display employee data, wages, and total company wage expense
	cout << "\n";
    cout << left << setw(WIDTH_L) << "    " + string((WIDTH_L + WIDTH_R + 8), '-') << "\n";
	cout << "    QuickLeague Employee Wage Totals\n";
    cout << left << setw(WIDTH_L) << "    " + string((WIDTH_L + WIDTH_R + 8), '-') << "\n";
    cout << left << setw(WIDTH_L) << "    Employee Name" << right << setw(WIDTH_R) << "Employee Status" << right << setw(12) << "Wages\n";
    cout << left << setw(WIDTH_L) << "    " + string((WIDTH_L + WIDTH_R + 8), '-') << "\n";
    for (int i = 0; i < COLS; ++i) {
        if (emp[0][i] != "") {
			wage_total += getWage(emp[1][i]);
            cout << left << setw(WIDTH_L) << "    " + emp[0][i] << right << setw(WIDTH_R) << emp[1][i] << right << setw(12) << getWage(emp[1][i]) << "\n";
        }
    }
    cout << left << setw(WIDTH_L) << "    " + string((WIDTH_L + WIDTH_R + 8), '-') << "\n";
    cout << left << setw(WIDTH_L) << "    All Employees" << right << setw(WIDTH_R) << right << setw(WIDTH_R) << "Total:" << right << setw(12) << wage_total << "\n";
}

// Main function
int main() {
	// Declare variables
    string emp[ROWS][COLS],
           file_name = "",
           emp_name = "";
    int    count = 0;
	char   selection = ' ';

	// Get the input file name from the user
	cout << fixed << setprecision(2);
    cout << string(64, '-') + "\n";
    cout << "Welcome to QuickLeague Employee Management Tool\n";
    cout << string(64, '-') + "\n\n";
    while (loadEmployees(emp, count) != 0);

	// Loop menu until user chooses to quit
    do {
        menu();
		cin >> selection;
        cin.ignore();
		selection = tolower(selection);

		// Execute the corresponding function based on user selection
        switch (selection) {
            case 'a':
			    printEmployees(emp);
                break;
            case 'b': 
			    saveEmployees(emp);
                break;
		    case 'c':
                hireEmployee(emp);
                break;
            case 'd':
				fireEmployee(emp);
                break;
            case 'e':
				displayWages(emp);
                break;
            default:
                cout << "Invalid selection. Please try again.\n";
		}
	} while (selection != 'e');

    return 0;
}
