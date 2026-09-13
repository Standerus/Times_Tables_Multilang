#pragma once      // only include this file once

// libraries included
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "System.h"      // project header file

using namespace std;      // use standard namespace

class Pupil : public System      // child class with pupil functions (inherits from system parent class)
{
   public:
	Pupil();      // default constructor
	~Pupil();      // destructor (for releasing the dynamic memory used up by the results array)
	Pupil(const Pupil &);      // copy constructor
	void print_array();
	void chooseTableNum();
	void chooseArithOp();
	void learnTables();
	void takeQuiz();
	void takeQuizMCQ();
	void updateFileRecord();
	void writeAttemptToFile(short, short);
	void setCurrentUser(System *);      // function to copy details the of the currently logged-in user (from a system object into this pupil object)

   private:
	short **QUIZ_RESULTS;
	short arithOp, tableNum;
};