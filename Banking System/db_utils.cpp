#include "db_utils.h"
#include <cstdlib>


sql::Connection* connectDB() {
    sql::mysql::MySQL_Driver* driver;
    sql::Connection* con;

    driver = sql::mysql::get_mysql_driver_instance();
    con = driver->connect("tcp://127.0.0.1:3306", "cpp_app", "password123");
    con->setSchema("bankingSystem");
    return con;
}

std::string login_user(sql:: Connection* con, const std::string& username, const std::string& password) {
    try {
        sql::PreparedStatement* pstmt = con->prepareStatement("SELECT role FROM users WHERE username = ? AND password = ?");
        pstmt->setString(1, username);
        pstmt->setString(2, password);
        sql::ResultSet* res = pstmt->executeQuery();
        if (res->next()) {
            std::string role = res->getString("role");
            delete res;
            delete pstmt;
            return role; // Return the user's role
        } else {
            delete res;
            delete pstmt;
            return "Invalid credentials"; // Invalid login
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQL error: " << e.what() << std::endl;
        return "Error during login";
    }
}