#include "db_utils.h"// Connector C++ main header
#include "user.h"

using namespace std;
using namespace sql;

int main() {
    try {
        sql::Connection* con = connectDB();

		string username, password;

		cout << "LOGIN" << endl;
		cout << "Username: "; cin >> username;
		cout << "Password: "; cin >> password;

		// Here you would typically verify the username and password against the database

		pair<string, string> info = login_user(con, username, password);
		string role = info.first;
		string user_id = info.second;

        if(role == "customer") {
			customer cust(username, con);
			int choice;
			do {
				cust.show_menu();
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

        } else if(role == "employee") {
            employee emp(username, con);
			int choice;
			do {
				emp.show_menu();
				cin >> choice;

				switch (choice) {
				case 1:
					// Implement view customer accounts
					cout << "Viewing customer accounts...\n";
					break;
				case 2:
					// Implement create new account
					createCustomer(con, user_id);
					break;
				case 3:
					// Implement manage customer profiles
					cout << "Managing customer profiles...\n";
					break;
				case 4:
					// Implement deposit funds
					cout << "Depositing funds...\n";
					break;
				case 5:
					// Implement withdraw funds
					cout << "Withdrawing funds...\n";
					break;
				case 6:
					// Implement delete account
					cout << "Deleting account...\n";
					break;
				case 7:
					// Implement change password
					cout << "Changing password...\n";
					break;
				case 8:
					cout << "Logging out...\n";
					break;
				default:
					cout << "Invalid choice. Please try again.\n";
				}

			} while (choice != 8);

        } else if(role == "head") {
            Manager mgr(username, con);
           
			int choice;
			do {
				mgr.show_menu();
				cin >> choice;
				switch (choice) {
				case 1:
					// Implement view all accounts
					cout << "Viewing all accounts...\n";
					break;
				case 2:
					// Implement view all employees
					cout << "Viewing all employees...\n";
					break;
				case 3:
					// Implement generate reports
					cout << "Generating reports...\n";
					break;
				case 4:
					// Implement current funds
					cout << "Viewing current funds...\n";
					break;
				case 5:
					// Implement manage employees
					createEmployee(con, username, user_id);
					break;
				case 6:
					// Implement change password
					cout << "Changing password...\n";
					break;
				case 7:
					cout << "Logging out...\n";
					break;
				default:
					cout << "Invalid choice. Please try again.\n";
				}
			} while (choice != 7);
        } else {
            cout << "Login failed: " << role << endl;
		}
        
		
        delete con;
    }
    catch (sql::SQLException& e) {
        cout << "Database error: " << e.what() << endl;
    }
    return 0;
}
