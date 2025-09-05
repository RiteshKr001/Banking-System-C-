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

		string role = login_user(con, username, password);

        
        
		

        delete con;
    }
    catch (sql::SQLException& e) {
        cout << "Database error: " << e.what() << endl;
    }
    return 0;
}
