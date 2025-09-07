#include "db_utils.h"// Required for std::unique_ptr

// Helper function to safely read a full line of input
static void getLine(const std::string& prompt, std::string& output) {
    std::cout << prompt;
    std::getline(std::cin >> std::ws, output); // std::ws consumes leading whitespace
}



sql::Connection* connectDB() {
    sql::mysql::MySQL_Driver* driver;
    sql::Connection* con;

    driver = sql::mysql::get_mysql_driver_instance();
    con = driver->connect("tcp://127.0.0.1:3306", "cpp_app", "password123");
    con->setSchema("bankingSystem");
    return con;
}

std::pair<std::string, std::string> login_user(sql:: Connection* con, const std::string& username, const std::string& password) {
    try {
        sql::PreparedStatement* pstmt = con->prepareStatement("SELECT role, user_id FROM users WHERE username = ? AND password = ?");
        pstmt->setString(1, username);
        pstmt->setString(2, password);
        sql::ResultSet* res = pstmt->executeQuery();
        if (res->next()) {
            std::string role = res->getString("role");
			std::string user_id = res->getString("user_id");
			std::string action = "User logged in -> " + username;
			createLog(con, action, user_id);
            delete res;
            delete pstmt;
            return { role, user_id }; // Return the user's role
        } else {
            delete res;
            delete pstmt;
            return { "Invalid credentials", ""}; // Invalid login
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL error: " << e.what() << std::endl;
        return { "Error during login", ""};
    }
}


void createEmployee(sql::Connection* con, std::string& user_name, std::string employee_id) {
    std::unique_ptr<sql::PreparedStatement> pstmt;
    std::unique_ptr<sql::ResultSet> res;
    try {
        std::cout << "Creating Empoyee id:" << std::endl;
        std::string username, password, role, user_id, name, contact;
        //taking all the employee details
        role = "employee";
        getLine("Enter Employee Name: ", name);
        getLine("Enter contact details: ", contact);
        getLine("Enter Username: ", username);
        getLine("Enter Password: ", password);

        con->setAutoCommit(false);

        // --- Insert into 'users' table ---
        pstmt.reset(con->prepareStatement("INSERT INTO users(username, password, role) VALUES (?, ?, ?)"));
        pstmt->setString(1, username);
        pstmt->setString(2, password);
        pstmt->setString(3, role);
        pstmt->execute();

        //get the last inserted user id
        pstmt.reset(con->prepareStatement("SELECT LAST_INSERT_ID() AS id"));
        res.reset(pstmt->executeQuery());
        if (res->next()) {
            user_id = res->getString("id");
        }

        //insert into employee table
        pstmt.reset(con->prepareStatement("INSERT INTO employees(user_id, name, contact) values(?, ?, ?)"));
        pstmt->setString(1, user_id);
        pstmt->setString(2, name);
        pstmt->setString(3, contact);
        pstmt->execute();

        //commit all the change
        con->commit();

        std::string action = "Employee created username -> " + username;
        createLog(con, action, employee_id);

        std::cout << "\nSuccess! Employee account created.\n";
        std::cout << "Username: " << username << std::endl;



    }
    catch (sql::SQLException& e) {
        std::cout << "\nTransaction failed. Rolling back changes.\n";
        std::cout << "Error: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ")" << std::endl;
        con->rollback(); // Rollback on error
    }
    catch (const std::runtime_error& e) {
        std::cout << "\nOperation failed.\n";
        std::cout << "Error: " << e.what() << std::endl;
        con->rollback(); // Also rollback on logical errors
    }
}

void createLog(sql::Connection* con, std::string& action, std::string& user_id) {
    std::unique_ptr<sql::PreparedStatement> pstmt;
    try {
        con->setAutoCommit(false);
        pstmt.reset(con->prepareStatement("insert into logs(performed_by, action) values(?, ?)"));
        pstmt->setString(1, user_id);
        pstmt->setString(2, action);
        pstmt->execute();

        con->commit();
    }
    catch (sql::SQLException& e) {
        std::cout << "\nLog creation failed. Rolling back changes.\n";
        std::cout << "Error: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ")" << std::endl;
        con->rollback();
    }
}

void createCustomer(sql::Connection* con, std::string& employee_user_id) {
    std::unique_ptr<sql::PreparedStatement> pstmt;
    std::unique_ptr<sql::ResultSet> res;

    try {
        std::cout << "Creating New Customer Account..." << std::endl;
        std::string name, contact, username, password;

        const std::string role = "customer";

        //Use std::getline for safe input with spaces
        getLine("Enter Customer Name: ", name);
        getLine("Enter contact details: ", contact);
        getLine("Enter Username: ", username);
        getLine("Enter Password: ", password);

        con->setAutoCommit(false);

        pstmt.reset(con->prepareStatement("insert into users(username, password, role) values(? , ?, ?)"));
        pstmt->setString(1, username);
        pstmt->setString(2, password);
        pstmt->setString(3, role);
        pstmt->execute();

        std::string user_id;
        pstmt.reset(con->prepareStatement("SELECT LAST_INSERT_ID() AS id"));
        res.reset(pstmt->executeQuery());
        if (res->next()) {
            user_id = res->getString("id");
        }

        pstmt.reset(con->prepareStatement("insert into customers(user_id, name, contact, employee_id) values(?, ?, ?, ?)"));
        pstmt->setString(1, user_id);
        pstmt->setString(2, name);
        pstmt->setString(3, contact);
        pstmt->setString(4, employee_user_id);
        pstmt->execute();

        con->commit();

        std::string action = "new cutomer account created username -> "+username;
        createLog(con, action, employee_user_id);

        std::cout << "\nSuccess! Customer account created.\n";
        std::cout << "Username: " << username << std::endl;
    }
    catch (sql::SQLException& e) {
        std::cout << "\nTransaction failed. Rolling back changes.\n";
        std::cout << "Error: " << e.what() << " (MySQL error code: " << e.getErrorCode() << ")" << std::endl;
        con->rollback(); // Rollback on error
    }
    catch (const std::runtime_error& e) {
        std::cout << "\nOperation failed.\n";
        std::cout << "Error: " << e.what() << std::endl;
        con->rollback(); // Also rollback on logical errors
    }
}
