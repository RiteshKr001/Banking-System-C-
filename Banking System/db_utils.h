#pragma once
#include <cstdlib>
#include <memory>
#include <string>
#include <iostream>
#include <mysql/jdbc.h>  // Connector C++ main header

sql::Connection* connectDB(void);
std::pair<std::string, std::string> login_user(sql::Connection* con, const std::string& username, const std::string& password);
void createEmployee(sql::Connection* con, std::string& user_name, std::string employee_id);
void createLog(sql::Connection* con, std::string& action, std::string& user_id);
void createCustomer(sql::Connection* con, std::string& employee_user_id);

//transactios
void depositFunds(sql::Connection* con, std::string& employee_user_id);
void withdrawFunds(sql::Connection* con, std::string& employee_user_id);
void viewAccountBalance(sql::Connection* con, std::string& customer_user_id);
void transferFunds(sql::Connection* con, std::string& customer_user_id);
void viewTransactionHistory(sql::Connection* con, std::string& customer_user_id);
void viewCustomerAccounts(sql::Connection* con, std::string& employee_user_id);
void viewAllAccounts(sql::Connection* con, std::string& manager_user_id);
void viewAllEmployees(sql::Connection* con, std::string& manager_user_id);
void generateReports(sql::Connection* con, std::string& manager_user_id);
void currentFunds(sql::Connection* con, std::string& manager_user_id);
void changePassword(sql::Connection* con, std::string& user_id, const std::string& username);
void deleteAccount(sql::Connection* con, std::string& employee_user_id);
// Utility function to safely read a full line of input
static void getLine(const std::string& prompt, std::string& output);