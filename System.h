#pragma once      // only include this file once

// libraries included
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;      // use standard namespace

struct userDetails      // structure for storing an indidvidual user record
{
	string userFirstName, userUserName, userPassword, userTeacher;
	short userLevel, userMaxNum, userTableNum, userDojoPoints, userClassRoom, userQuizType, userFileRow;
};

class System      // parent class with shared funtions for the whole system (pupil and teacher classes inherit from it)
{
   public:
	System();      // default constructor
	bool login(ifstream &);
	short validateNumEntry(short, short);
	short validationCheck();
	char validationCheckMCQ();
	short initialMenu();
	short pupilMenu();
	short teacherMenu();
	short manageUsersMenu();
	bool isString(const string &);

	// accessor functions
	string getFirstName() const;
	string getUserName() const;
	string getPassword() const;
	string getTeacher() const;
	short getLevel() const;
	short getMaxNum() const;
	short getTableNum() const;
	short getDojoPoints() const;
	short getClassRoom() const;
	short getQuizType() const;
	short getFileRow() const;

   protected:
	userDetails currentUser;      // protected object, for storing the record of the curently logged-in user
};