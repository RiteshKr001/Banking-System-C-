#include "db_utils.h"
#include "user.h"

using namespace std;

void customer::show_menu() {
	cout << "\nCustomer Menu:\n";
	cout << "1. Account Details\n";
	cout << "2. View Account Balance\n";
	cout << "3. Transfer Funds\n";
	cout << "4. View Transaction History\n";
	cout << "5. Change Password\n";
	cout << "6. Logout\n";
	cout << "Enter your choice: ";
	
}

void employee::show_menu() {
		cout << "\nEmployee Menu:\n";
		cout << "1. View Customer Accounts\n";
		cout << "2. Create New Account\n";
		cout << "3. Manage Customer Profiles\n";
		cout << "4. Deposit Funds\n";
		cout << "5. Withdraw Funds\n";
		cout << "6. Delete Account\n";
		cout << "7. Change Password\n";
		cout << "8. Logout\n";
		cout << "Enter your choice: ";
}

void Manager::show_menu() {
	cout << "\nManager Menu:\n";
	cout << "1. View All Accounts\n";
	cout << "2. View All Employees\n";
	cout << "3. Generate Reports\n";
	cout << "4. current funds\n";
	cout << "5. Employees SignUp\n";
	cout << "6. Change Password\n";
	cout << "7. Logout\n";
	cout << "Enter your choice: ";
	
}