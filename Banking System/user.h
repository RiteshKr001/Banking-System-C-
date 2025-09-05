#pragma once
#include <string>
#include <mysql/jdbc.h>  // Connector C++ main header

class User {
protected:
	const std::string username;
	const sql::Connection* con;
public:
	User(const std::string& user, sql::Connection* connection) : username(user), con(connection) {}

	virtual ~User() {}

	virtual void show_menu() = 0;
};

class customer : public User {
public:
	customer(const std::string& user, sql::Connection* connection) : User(user, connection) {}
	void show_menu() override;
};

class employee : public User {
	public:
	employee(const std::string& user, sql::Connection* connection) : User(user, connection) {}
	void show_menu() override;
};

class Manager : public User {
	public:
	Manager(const std::string& user, sql::Connection* connection) : User(user, connection) {}
	void show_menu() override;
};