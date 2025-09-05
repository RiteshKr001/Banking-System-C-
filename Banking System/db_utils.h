#pragma once
#include <string>
#include <iostream>
#include <mysql/jdbc.h>  // Connector C++ main header

sql::Connection* connectDB(void);
std::string login_user(sql::Connection* con, const std::string& username, const std::string& password);