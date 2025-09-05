#include "db_utils.h"
#include "user.h"

using namespace std;

void customer::show_menu() {
	int choice;
	do {
		cout << "\nCustomer Menu:\n";
		cout << "1. Account Details\n";
		cout << "2. View Account Balance\n";
		cout << "3. Transfer Funds\n";
		cout << "4. View Transaction History\n";
		cout << "5. Change Password\n";
		cout << "6. Logout\n";
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
			case 1:
				// Implement view account balance
				cout << "Viewing account details...\n";
				break;
			case 2:
				// Implement deposit funds
				cout << "Account Balance...\n";
				break;
			case 3:
				// Implement withdraw funds
				cout << "transfer funds...\n";
				break;
			case 4:
				// Implement transfer funds
				cout << "Viewing transaction history...\n";
				break;
			case 5:
				// Implement view transaction history
				cout << "Changing password...\n";
				break;
			case 6:
				cout << "Logging out...\n";
				break;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	} while (choice != 6);
}

void employee::show_menu() {
	int choice;
	do {
		cout << "\nEmployee Menu:\n";
		cout << "1. View Customer Accounts\n";
		cout << "2. Create New Account\n";
		cout << "3. Manage Customer Profiles\n";
		cout << "4. Change Password\n";
		cout << "5. Logout\n";
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
			case 1:
				// Implement view customer accounts
				cout << "Viewing customer accounts...\n";
				break;
			case 2:
				// Implement approve/reject account applications
				cout << "Approving/Rejecting account applications...\n";
				break;
			case 3:
				// Implement manage customer profiles
				cout << "Managing customer profiles...\n";
				break;
			case 4:
				// Implement change password
				cout << "Changing password...\n";
				break;
			case 5:
				cout << "Logging out...\n";
				break;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	} while (choice != 5);
}