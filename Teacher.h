#pragma once      // only include this file once

// libraries included
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "System.h"      // project header file

using namespace std;      // use standard namespace

class Teacher : public System      // child class with teacher functions (inherits from system parent class)
{
   public:
	Teacher();      // default constructor
	Teacher(short);      // constructor (with one parmeter of type short)
	void setCurrentUser(System *);      // function to copy details of the currently loged-in user (from a system object into this teacher object)
	void addRow(userDetails &);
	void loadUsersFromFile();
	void writeUsersToFile();
	void printClassDetails() const;      // function to display all user records
	void editUser(short);
	void addUser();
	void removeUser(short);
	void displayFileContents(const string &);
	short extractScore(const string &);
	string extractTimestamp(const string &, const string &);      // function to extract the timestamp from an attempt filename
	void buildAttemptList(const string &, vector<string> &, vector<string> &, vector<short> &);      // funtion to build lists of: attempt filenames, timestamps and scores for a pupil
	void viewStudentQuizAttempts();
	void viewStudentStatistics();
	void viewClassStatistics();

	// accessor functions
	string getFirstName(short) const;
	string getUserName(short) const;
	string getPassword(short) const;
	string getTeacher(short) const;
	short getLevel(short) const;
	short getMaxNum(short) const;
	short getTableNum(short) const;
	short getDojoPoints(short) const;
	short getClassRoom(short) const;
	short getQuizType(short) const;
	short getRows() const;

	// OVERLOADED OPERATORS
	Teacher &operator+=(short);      //adder operator to add years of service
	bool operator==(const Teacher &) const;      //comparator operator to compare YOS
	friend istream &operator>>(istream &, Teacher &);      // input operator for YOS
	friend ostream &operator<<(ostream &, const Teacher &);      // output operator for YOS

   private:
	vector<userDetails> classGroup;      // private vector, for storing all user records for teacher functionality
	short yearsOfService;      // private variable for YOS overloaded operators
};