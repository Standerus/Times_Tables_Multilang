/*Twelve Times Tables*/

// included libraries
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
using namespace std;		// standard namespace

struct userDetails		// global structure of variables
{
	string userFirstName, userUserName, userPassword, userTeacher;
	short userLevel, userMaxNum, userTableNum, userDojoPoints, userClassRoom, userQuizType, userFileRow = 0;
} currentUser;

const short NUM_QUESTIONS = 20;		// global setting for number of quiz questions
const short MAX_TIMESTAMP = 13;		// global variable for timer, not fully utilised
const bool DEBUG = false;		// define a boolean constant to be called DEBUG and set to true / false

// global function prototype declarations
short menu();		// function protoype with one formal parameter
short validationCheck();		// f. prototype for validation of number-type user input
short extractScore(const string &);		// f. prototype for obtaining score from attempt file
void chooseTableNumToLearn(short &, short);		// function prototype with a call by reference formal parameter
void chooseArithOp(short &);		// f. prototype for arithmetic operation type selection
void learnTables(short, short);		// f. prototype for learning tables
void initialiseQuizArray(short **);		 // f. prototype
void printArray(short **);		 // f. prototype with 1 2D array parameter 
void takeQuiz(short **, short);		// f. prototype for the regular quiz
void takeQuizMCQ(short **, short);		// f. prototype for the MCQ quiz
void writeQuizAttemptToFile(short **, short &);		// f. prototype for recording quiz attempts
void writeDataToFile(vector<userDetails> &);		// f. prototype for writing to txt file
void editUser(vector<userDetails> &, short);		// f. prototype for editing user details
void addUser(vector<userDetails> &);		// f. prototype to add new user
void exitProgramme();		//  f. prototype
void get_date(char *);		// pass in array as call by reference
void showResults(short **);		// display results & award DojoPoints
void updateCurrentUser();		// ship currentUser changes back to users.txt
void displayFileContents(const string &);		// function for displaying txt file contents
void buildAttemptList(const string &, vector<string> &, vector<string> &, vector<short> &);		// for creating a list of attempts of each student
void viewStudentQuizAttempts(const vector<userDetails> &);		// for viewing quiz attempts of each student
void viewStudentStatistics(const vector<userDetails> &);		// for viewing indidvidual student statistics
void viewClassStatistics(const vector<userDetails> &);		// for viewing overall class statistics
bool login(ifstream &);		// f. prototype for logging into programme
bool isString(const string &);		// f. prototype for letters-only check for usernames
char validationCheckMCQ();		// f. prototype for validation of letter-type user input
string extractTimestamp(const string &, const string &);		// f. prototype for unique timestamp ID creation

int main()		// system function
{
	short menu_choice, arithOp, tableNum, i, **QUIZ_RESULTS;		// local variables
	
	// attempt to open users txt file
	ifstream fin("users.txt", ios::in);
	if(fin.fail())
	{
		cout << "Error opening users file!\n";
		exit(1);		// end programme
	}
	
	while (!login(fin));		// repeat while not logged in
	fin.close();		// close file stream
	
	userDetails temp;		// temporary structure variable
	vector <userDetails> classGroup;		// vector of structure variables
	
	for(;;)		// while (1) or while (true)
	{
		system("CLS");
		cout << "Welcome " << currentUser.userFirstName << "!" << endl;		// greeting
		
		menu_choice = menu();		// function call with one argument
		
		if(currentUser.userLevel == 1)		// level is 1 - teacher
		{
			classGroup.clear();		// clear vector to avoid duplicate entries each menu loop
			fin.open("users.txt", ios::in);		// open file stream
			if(fin.fail())
				perror(" ");
			if(fin.is_open())
			{
				i = 0;		// reset row counter before reading the file
				while(fin >> temp.userFirstName >> temp.userUserName >> temp.userPassword >> temp.userLevel
				          >> temp.userMaxNum >> temp.userTableNum >> temp.userDojoPoints >> temp.userTeacher
				          >> temp.userClassRoom >> temp.userQuizType)		// while successfully reading the file...
				{
					// ...populate the classGroup vector
					temp.userFileRow = i;			// store the file row for later editing/removal
					classGroup.push_back(temp);		// add row to vector
					i++;
				}		// end of while
			}		// end of if
			fin.close();		// close file stream
			
			// list of users read into vector
			if(DEBUG)		// decision check
			{
				for(i = 0; i < classGroup.size(); i++)		// loop over range
				{
					cout << i+1 << ". " << classGroup[i].userFirstName << endl;
				}
			}
			
			switch(menu_choice)		// branch on selected value of menu_choice
			{
				case 1: // Manage users option
				{
					// local variable declarations
				    short userManageChoice;
				    short userIndex;
				
				    cout << "Manage Users\n";
				    cout << "1. Edit user\n2. Add user\n3. Remove user\n";
				    userManageChoice = validationCheck();		// validate user selection
				
				    if (userManageChoice == 1)		// decision check
				    {
				        cout << "Please select user to edit:\n";
				        for (i = 0; i < (short)classGroup.size(); i++)		// loop over range of the class
				            cout << i + 1 << ". " << classGroup[i].userFirstName << " (" << classGroup[i].userUserName << ")\n";
				
				        userIndex = validationCheck();		// validate user index
				        
				        if (userIndex >= 1 && userIndex <= (short)classGroup.size())		// decision check; is userIndex between 1 and the classGroup.size?
				        {
				            editUser(classGroup, (short)(userIndex - 1));
				            writeDataToFile(classGroup);
				        }
				        
				        else
				            cout << "Invalid user number!\n";
				    }
				    
				    else if (userManageChoice == 2)
				    {
				        addUser(classGroup);
				        writeDataToFile(classGroup);
				    }
				    
				    else if (userManageChoice == 3)
				    {
				        cout << "Select user to remove:\n";
				        for (i = 0; i < (short)classGroup.size(); i++)
				            cout << i + 1 << ". " << classGroup[i].userFirstName
				                 << " (" << classGroup[i].userUserName << ")\n";
				
				        userIndex = validationCheck();		// validate user index
				        
				        if (userIndex >= 1 && userIndex <= (short)classGroup.size())		// decision check
				        {
				            classGroup.erase(classGroup.begin() + (userIndex - 1));
				            writeDataToFile(classGroup);
				        }
				        
				        else
				            cout << "Invalid user number!\n";
				    }
				    else
				        cout << "Invalid option!\n";
				    break;		// exit loop
				}

				case 2:		// View student quiz attempt option
				{
					cout << "View student quiz attempt\n";
					viewStudentQuizAttempts(classGroup);
					system("pause");		// run OS command
					break;		// exit loop
				}
				
				case 3:		// View class statistics option
				{
					cout << "View class statistics\n";
					viewClassStatistics(classGroup);
					system("pause");		// run OS command
					break;		// exit loop
				}
				case 4:		// View student statistics option
				{
					cout << "View student statistics\n";
					viewStudentStatistics(classGroup);
					system("pause");		// run OS command
					break;		// exit loop
				}
					
				case 5:		// exit option
				{
					cout << "Exit Programme\n";
					exit(1);		// end programme
				}
					
				default:		// default case
					cout << "Invalid menu choice!\n";		// (pupil should never see this!)
			}		// end of switch
		}		// end of if
		
		else		// level is 2 - pupil
		{
			switch(menu_choice)		// branch on value of menu_choice
			{
			case 1:		// tables option
				cout << "Learn tables\n";
				chooseTableNumToLearn(tableNum, currentUser.userMaxNum);		// function call
				chooseArithOp(arithOp);
				learnTables(tableNum, arithOp);
				break;		// exit loop
		
			case 2:		// quiz option
				cout << "Take quiz\n";		// display output
		
				// create a dynamic array
				QUIZ_RESULTS = new short *[NUM_QUESTIONS];
				for(i = 0; i < NUM_QUESTIONS; i++)
				{
					QUIZ_RESULTS[i] = new short [6];
				}
		
				// quiz type is stored on the user record: 1 = standard, 2 = MCQ
				if(currentUser.userQuizType == 2)
					takeQuizMCQ(QUIZ_RESULTS, 3);
				else
					takeQuiz(QUIZ_RESULTS, 3);
		
				// show results & award DojoPoints
				showResults(QUIZ_RESULTS);
		
				// write attempt to file and ship DojoPoints to users.txt
				writeQuizAttemptToFile(QUIZ_RESULTS, currentUser.userDojoPoints);
				updateCurrentUser();
		
				for(i = 0; i < NUM_QUESTIONS; i++)
				{
					delete []QUIZ_RESULTS[i];		// empty temporary array contents
				}
				delete []QUIZ_RESULTS;		// purge temporary array from heap
				break;		// exit loop
		
			case 3:		// exit option
				cout << "Exiting now...\n";		// display output
				exit(1);		// end programme
		
			default:		// default case
				cout << "Invalid menu choice!\n";		// (pupil should never see this!)
			}		// end of switch 
		}		// end of else
	}		// end of for
	return 0;		// return zero
}		// end of main

// function to write to txt file
void writeDataToFile(vector<userDetails> &v)		// function header
{
	// local variable declarations
	short i;
	ofstream fout;
	
	fout.open("users.txt", ios::out);		// open file stream
	if (fout.fail())		// decision check; did the txt file open successfully?
	{
		cout << "Error opening users file!\n";
		return;
	}
	
	for (i = 0; i < (short)v.size(); i++)		// loop over range
	{
		// ship user data from vector to .txt file
		fout << v[i].userFirstName << ' '
		     << v[i].userUserName  << ' '
		     << v[i].userPassword  << ' '
		     << v[i].userLevel     << ' '
		     << v[i].userMaxNum    << ' '
		     << v[i].userTableNum  << ' '
		     << v[i].userDojoPoints<< ' '
		     << v[i].userTeacher   << ' '
		     << v[i].userClassRoom << ' '
		     << v[i].userQuizType  << endl;
	}
	
	fout.close();		// close file stream
	return;
}

// function to edit user details
void editUser(vector<userDetails> &v, short r)		// function header
{
	if (r < 0 || r >= (short)v.size())		// does r fall between zero and the vector size?
	{
		cout << "Invalid user index!\n";
		return;
	}

	cout << "Editing user: " << v[r].userFirstName << " (" << v[r].userUserName << ")\n";

	cout << "Enter new first name: ";
	cin >> v[r].userFirstName;		// read user input

	cout << "Enter new max number (current " << v[r].userMaxNum << "): ";
	v[r].userMaxNum = validationCheck();		// validate new max num.

	cout << "Enter new dojo points (current " << v[r].userDojoPoints << "): ";
	v[r].userDojoPoints = validationCheck();		// validate new dojo points

	return;
}

// function to add new user
void addUser(vector<userDetails> &v)
{
	userDetails tmp;

	cout << "Enter first name: ";
	cin >> tmp.userFirstName;		// read user input

	cout << "Enter username: ";	
	cin >> tmp.userUserName;		// read user input
	while(!isString(tmp.userUserName))		// repeat while username is not a string
	{
		cout << "Invalid username. Letters only.\n";
		cout << "Enter username: ";	
		cin >> tmp.userUserName;		// read user input
	}

	cout << "Enter password: ";
	cin >> tmp.userPassword;		// read user input
	cout << "Enter level (1 = teacher, 2 = pupil): ";
	tmp.userLevel = validationCheck();		// validate new user level
	cout << "Enter max number: ";
	tmp.userMaxNum = validationCheck();		// validate new user max num.
	cout << "Enter table number: ";
	tmp.userTableNum = validationCheck();		// validate new user table num.
	cout << "Enter dojo points: ";
	tmp.userDojoPoints = validationCheck();		// validate new user dojo points
	cout << "Enter teacher username: ";
	cin >> tmp.userTeacher;		// read user input
	cout << "Enter classroom: ";
	tmp.userClassRoom = validationCheck();		// validate new user classroom
	cout << "Enter quiz type: ";
	tmp.userQuizType = validationCheck();		// validate new user quiz type
	tmp.userFileRow = (short)v.size();
	v.push_back(tmp);		// append to vector

	return;	
}

// function for choosing number to practice
void chooseTableNumToLearn(short &tnum, short mx)		// function header
{
	do		// start of do-while loop
	{
		cout << "Please enter the number want to learn:\n";		// function header w/ call by ref. formal parameters
		cin >> tnum;		//  read user input
		if (tnum < 1 || tnum > mx)		// decision check
			cout << "Error: please enter a number between 1 and " << mx << "!\n";
	}
	while(tnum < 1 || tnum > mx);		// do you need to loop again? - check the test condition
return;
}

// function for arithmetic operation type
void chooseArithOp(short &athop)		// function header w/ call by ref formal parameters
{
	cout << "Please choose from the options below:\n";
	cout << "1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n";
	cin >> athop;		//  read user input
return;
}

// function with logic for learning tables
void learnTables(short tnum, short athop)		// function header w/ call by value formal parameters
{
	short i, ans;		// local variables
	cout << "Learn the tables for " << tnum << endl;
	switch(athop)			// athop - 1, 2, 3 or 4
	{
		case 1:		// addition option
			cout << "ADDITION TABLES\n";
			for (i = 0; i <= 12; i++)
			{
				cout << "What is " << tnum << "+" << i << "?\n";
				ans = validationCheck();
				if (ans == tnum + i)		// 'if/ else if/ else' appraoch to user input validation
					cout << "Correct, well done " << currentUser.userFirstName << "!\n";
				else if (ans > tnum + i)
					{
						cout << "Hint: it's lower!\n";
						i--;
					}
				else
					{
						cout << "Hint: it's higher!\n";
						i--;		// decrement the current counter 'i' by 1
					}
			}		// end of for loop
			break;		// exit loop
			
		case 2:		// subtraction option
			cout << "SUBTRACTION TABLES\n";
			for (i = tnum; i <= tnum + 12; i++)
			{
				do		// 'do while' approach to user input validation
				{
					cout << "What is " << i << "-" << tnum << "?\n";
					ans = validationCheck();		// validate answer
					if (ans == i - tnum)
					
						cout << "Correct, well done " << currentUser.userFirstName << "!\n";
					else if (ans > i - tnum)
							cout << "Hint: it's lower!\n";
							
					else
							cout << "Hint: it's higher!\n";
				}
				while(ans != i - tnum);		// repeat until answer is correct
			}
			break;		// exit loop
			
		case 3:		// multiplication option
			cout << "MULTIPLICATION TABLES\n";
			for (i = 0; i <= 12; i++)		// increment i between 0 and 12
			{
				do		// 'do while' approach
				{
					cout << "What is " << tnum << "x" << i << "?\n";
					ans = validationCheck();		// validate user answer is an acceptable short
					if (ans == tnum * i)
						cout << "Correct, well done " << currentUser.userFirstName << "!\n";
						
					else if (ans > tnum * i)
							cout << "Hint: it's lower!\n";
							
					else
							cout << "Hint: it's higher!\n";	
				}                        
				while(ans != tnum * i);		// repeat until the answer is correct
			}
			break;		// exit loop
			
		case 4:		// division option
			cout << "DIVISION TABLES\n";
			for (i = tnum; i <= tnum * 12; i += tnum)		// increment i by the value of tnum, between tnum and (12*tnum)
			{
				do		// 'do while' approach
				{
					cout << "What is " << i << "/" << tnum << "?\n";
					ans = validationCheck();		// validate user answer
					if (ans == i / tnum)
						cout << "Correct, well done " << currentUser.userFirstName << "!\n";
						
					else if (ans > i / tnum)
							cout << "Hint: it's lower!\n";
							
					else
							cout << "Hint: it's higher!\n";
				}                       
				while(ans != i / tnum);		// repeat until answer is correct
			}
			break;		// exit loop
			
		default:		// default case
			cout << "Invalid learn tables option!\n";
	}		// end of switch
return;
}

short menu()		// function header
{
	short choice;		// function definition
	cout << "Choose from the options below:\n";

	if(currentUser.userLevel == 1)		// teacher - 1
	{
		cout << "1. Manage Users\n2. View student quiz attempts\n3. View class statistics\n4. View student statistics\n5. Exit programme\n";
	}

	else		// pupil - 2
	{
		//Quiz type is stored in users.txt as userQuizType (1 = standard, 2 = multiple choice)
		cout << "1. Learn tables\n2. Take quiz\n3. Quit\n";
	}

	cout << ">> ";		// not required but useful guidance for the user
	cin >> choice;		// read user input

return choice;		// return the value of choice variable back to fucntion call
}		// end of menu function

// function with logic for the regular quiz
void takeQuiz(short **qz, short lives)		// header
{
	// declare local variables
	short i;
	short operand1, rndArithOp, operand2, actualAns, userAns, correct;
	short consecutiveWrong = 0;
	short consecutiveCorrect = 0;

	initialiseQuizArray(qz);		// intialise array qz
	srand(time(0));		// seed random number generator

	cout << "(Enter 999 to quit)\n";

	for(i = 0; i < NUM_QUESTIONS; i++)		// loop over range
	{
		correct = 0;		// assign value
		rndArithOp = rand() % 4 + 1;		// 1..4

		switch(rndArithOp)		// branch on value
		{
			case 1:		// addition option
				operand1 = rand() % currentUser.userMaxNum + 1;		// 1...maxNum
				operand2 = rand() % 12 + 1;		// 1...12
				actualAns = operand1 + operand2;		// assign value
				cout << "Q" << i + 1 << ". What is " << operand1 << " plus " << operand2 << "?\n";
				userAns = validationCheck();		// validate user answer
				if(userAns == 999)		// early exit option
					return;
				break;		// exit loop

			case 2:		// subtraction option (operand2 cannot be bigger than operand1)
				operand1 = rand() % currentUser.userMaxNum + 1;		// generate random value
				operand2 = rand() % 12 + 1;		// generate random value
				while(operand1 < operand2)		// repeat while condition true
					operand1 = rand() % currentUser.userMaxNum + 1;		// generate random value
				actualAns = operand1 - operand2;
				cout << "Q" << i + 1 << ". What is " << operand1 << " take away " << operand2 << "?\n";
				userAns = validationCheck();
				if(userAns == 999)		// early exit option
					return;
				break;		// exit loop

			case 3:		// multiplication option
				operand1 = rand() % currentUser.userMaxNum + 1;		// generate random value
				operand2 = rand() % 12 + 1;		// generate random value
				actualAns = operand1 * operand2;		// assign value
				cout << "Q" << i + 1 << ". What is " << operand1 << " times " << operand2 << "?\n";
				userAns = validationCheck();		// validate user answer
				if(userAns == 999)		// early exit option
					return;
				break;		// exit loop

			case 4:		// division option (should be an integer result)
			{
				// declare variables
				short divisor = rand() % 12 + 1;
				short quotient = rand() % currentUser.userMaxNum + 1;
				operand2 = divisor;
				operand1 = divisor * quotient;
				actualAns = operand1 / operand2;
				cout << "Q" << i + 1 << ". What is " << operand1 << " divided by " << operand2 << "?\n";
				userAns = validationCheck();		// validate user answer
				if(userAns == 999)		// early exit option
					return;
				break;		// exit loop
			}

			default:		// default case
				operand1 = operand2 = actualAns = userAns = 0;		// assign value
				break;		// exit loop
		}

		if(actualAns == userAns)
			correct = 1;

		// store results to array
		qz[i][0] = operand1;		// assign value
		qz[i][1] = rndArithOp;		// assign value
		qz[i][2] = operand2;		// assign value
		qz[i][3] = userAns;		// assign value
		qz[i][4] = actualAns;		// assign value
		qz[i][5] = correct;		// assign value

		// lives logic
		if(correct == 1)		// decision check; is the pupil answering correctly?
		{
			consecutiveCorrect++;		// increment consecutiveCorrect
			consecutiveWrong = 0;		// initialise consecutiveWrong to 0

			// if two right in a row, increment lives
			if(consecutiveCorrect == 2)
			{
				if(lives < 3)
				{
					lives++;
					cout << "You've gained a life! Lives: " << lives << endl;
				}
				consecutiveCorrect = 0;		// return consecutiveCorrect to 0
			}
		}
		
		else		// pupil is answering incorrectly
		{
			consecutiveWrong++;		// increment consecutiveWrong
			consecutiveCorrect = 0;		// initialise consecutiveCorrect to 0
		
			// if two wrong in a row, decrement lives
			if(consecutiveWrong == 2)		// decision check
			{
				lives--;
				consecutiveWrong = 0;
				cout << "You've lost a life! Lives: " << lives << endl;
				
				// if lives exhausted...
				if(lives <= 0)
				{
					cout << "No lives remaining! Quiz attempt ended.\n";
					return;
				}
			}
		}		// end of else
	}		// end of for
	return;
}		// end of function

// function with logic for the MCQ quiz
void takeQuizMCQ(short **qz, short lives)		// header
{
	// variable declarations
	short i, operand1, rndArithOp, operand2, actualAns, userAns;
	short opt[4];
	char pick;
	short correct;
	short correctIndex;
	short userIndex;
	short consecutiveWrong = 0;
	short consecutiveCorrect = 0;

	initialiseQuizArray(qz);
	srand(time(0));		// seed random generator
	cout << "(Enter 999 to quit)\n";

	for(i = 0; i < NUM_QUESTIONS; i++)		// loop over range
	{
		correct = 0;
		rndArithOp = rand() % 4 + 1;		// generate random value

		// default operands
		operand1 = rand() % currentUser.userMaxNum + 1;		// generate random value
		operand2 = rand() % 12 + 1;		// generate random value

		// compute actual answer
		if(rndArithOp == 1)
		{
			actualAns = operand1 + operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " plus " << operand2 << "?\n";
		}
		
		else if(rndArithOp == 2)
		{
			while(operand1 < operand2)
				operand1 = rand() % currentUser.userMaxNum + 1;		// generate random value
			actualAns = operand1 - operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " take away " << operand2 << "?\n";
		}
		
		else if(rndArithOp == 3)
		{
			actualAns = operand1 * operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " times " << operand2 << "?\n";
		}
		
		else
		{
			// division (integer result ensured)
			short divisor = rand() % 12 + 1;
			short quotient = rand() % currentUser.userMaxNum + 1;
			operand2 = divisor;
			operand1 = divisor * quotient;
			actualAns = operand1 / operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " divided by " << operand2 << "?\n";
		}

		// create 4 options (one correct & three wrong)
		opt[0] = actualAns;		// assign value
		opt[1] = actualAns + (rand() % 5 + 1);		// generate random value
		opt[2] = actualAns - (rand() % 5 + 1);		// generate random value
		opt[3] = actualAns + (rand() % 9 + 2);		// generate random value

		if(opt[2] < 0)		// decision check
			opt[2] = 0;		// assign value

		// ensure options are not duplicates
		for(short a = 0; a < 4; a++)
		{
			for(short b = a + 1; b < 4; b++)
			{
				if(opt[a] == opt[b])
					opt[b] = opt[b] + 1;
			}
		}

		// shuffle options
		for(short s = 0; s < 10; s++)
		{
			short x = rand() % 4;
			short y = rand() % 4;
			short tmp = opt[x];
			opt[x] = opt[y];
			opt[y] = tmp;
		}

		// locate the correct answer
		correctIndex = 0;
		for(short k = 0; k < 4; k++)
		{
			if(opt[k] == actualAns)
				correctIndex = k;
		}

		cout << "a) " << opt[0] << "\n";
		cout << "b) " << opt[1] << "\n";
		cout << "c) " << opt[2] << "\n";
		cout << "d) " << opt[3] << "\n";

		pick = validationCheckMCQ();
		if(pick == '9')		// 999 exit
		return;

		// convert a/b/c/d choice to numeric answer
		if(pick == 'a') userAns = opt[0];
		else if(pick == 'b') userAns = opt[1];
		else if(pick == 'c') userAns = opt[2];
		else userAns = opt[3];

		if(userAns == actualAns)
			correct = 1;

		// store results
		qz[i][0] = operand1;
		qz[i][1] = rndArithOp;
		qz[i][2] = operand2;
		qz[i][3] = userAns;
		qz[i][4] = actualAns;
		qz[i][5] = correct;

		// lives logic MCQ implementation
		if(correct == 1)
		{
			consecutiveCorrect++;
			consecutiveWrong = 0;

			if(consecutiveCorrect == 2)
			{
				if(lives < 3)
				{
					lives++;
					cout << "You've gained a life! Lives: " << lives << endl;
				}
				consecutiveCorrect = 0;
			}
		}
		
		else
		{
			consecutiveWrong++;
			consecutiveCorrect = 0;

			if(consecutiveWrong == 2)
			{
				lives--;
				consecutiveWrong = 0;
				cout << "You've lost a life! Lives: " << lives << endl;

				if(lives <= 0)
				{
					cout << "No lives remaining! Quiz attempt ended.\n";
					return;
				}
			}
		}
	}
	return;
}

// function for initialising array q populated with short-type variables
void initialiseQuizArray(short **q)		// function header
{
	short i, j;		// declare variables
	
	for(i = 0; i < NUM_QUESTIONS; i++)
	{
		for(j = 0; j < 6; j++)
		q[i][j] = 0;		// assign value
		cout << endl;
	}
	return;
}

// function for printing array contents
void printArray(short **a)		// function header
{
	short i, j;		// declare variables
	
	for(i = 0; i < NUM_QUESTIONS; i++)
	{
		for(j = 0; j < 6; j++)
		cout << a[i][j] << '\t';
		cout << endl;
	}
	system("pause");		// wait until user input before continuing programme, allows array to be seen
	return;
}

// function with logic for user short-type input validation
short validationCheck()		// function header
{
	short int num;		// declare variable
	
	cout << ">> ";
	cin >> num;		// read user input
	
	while(cin.fail())		// if user enters a non-numeric value fail() will return true
	{
		cin.clear();		// read user input
		cin.ignore(80, '\n');		// read user input
		cout << "Invalid: non-numeric entry!\n";
		cout << ">> ";
		cin >> num;		// read user input
	}
	return num;		// return result
}

// function with logic for user char-type input validation
char validationCheckMCQ()
{
	string input;		// declare variable
	cout << ">> ";
	cin >> input;		// read user input
	
	// allow a-d OR the early exit value: 999
	while (input != "a" && input != "b" && input != "c" && input != "d" && input != "999")		// repeat while condition true
	{
		cout << "Invalid: enter a, b, c, d (or 999 to exit)\n";
		cout << ">> ";
		cin >> input;		// read user input
	}

	// if user entered 999, return a sentinel char that takeQuizMCQ() can detect
	if(input == "999")		// decision check
		return '9';		// return char
	
	return input[0];		// return result array
}

//function with logic for recording quiz attempts
void writeQuizAttemptToFile(short **qa, short &djp)		// function header
{
	short i, totalCorrect = 0;		// declare variables
	char the_date[MAX_TIMESTAMP];		// timestamp array (YYMMDDHHMMSS)

	// determine length of FIRSTNAME-YYMMDDHHMMSS-XXX.txt to store
	int sizeFName, arraySize;		// declare variable
	char *filename;		// declare variable
	char RND[4];		// declare variable

	// initialise timestamp array
	the_date[0] = '\0';		// assign value
	get_date(the_date);

	// calculate required filename size and allocate dynamic memory
	sizeFName = (int)strlen(currentUser.userFirstName.c_str());		// get c-string length
	arraySize = sizeFName + 22;		// 22 characters covers "-YYMMDDHHMMSS-XXX.txt" + '\0'
	filename = new char[arraySize];		// allocate dynamic memory
	if(filename == NULL)		// decision check
	{
		cout << "Error assigning dynamic memory!\n";		// display output
		exit(1);		// end programme
	}

	filename[0] = '\0';   // initialise so strcat starts at the beginning

	// create random 1..999
	int unique = rand() % 999 + 1;		// declare variable
	
	// convert integer to c-string using itoa
	itoa(unique, RND, 10);   // base 10 conversion
	
	// build filename (FIRSTNAME-YYMMDDHHMMSS-XXX.txt), connect c-strings
	strcat(filename, currentUser.userFirstName.c_str());
	strcat(filename, "-");
	strcat(filename, the_date);
	strcat(filename, "-");
	strcat(filename, RND);
	strcat(filename, ".txt");

	cout << "Writing quiz attempt to file...\n";
	ofstream fout;		// declare variable
	fout.open(filename, ios::out);		// open file stream

	if(fout.fail())
	{
		cout << "Cannot open file for writing!\n";
		delete [] filename;		// free dynamic memory
		exit(1);		// end programme
	}

	// header information
	fout << "Take quiz attempt\n";
	fout << "Name: " << currentUser.userFirstName
	     << "\t\tDate and Time: " << the_date << "\n\n";

	// write each attempted question line-by-line
	for(i = 0; i < NUM_QUESTIONS; i++)		// loop over range
	{
		if(qa[i][1] == 0)		// stop on unused row (early exit or lives have ended)
			break;		// exit loop
		fout << "Q" << i+1 << ". " << qa[i][0] << ' ';

		// operator decoding
		if (qa[i][1] == 1) fout << "+ ";
		else if (qa[i][1] == 2) fout << "- ";
		else if (qa[i][1] == 3) fout << "* ";
		else if (qa[i][1] == 4) fout << "/ ";
		else fout << "? ";
		fout << qa[i][2]
		     << " = " << qa[i][4]
		     << " | User answer: ";
		fout << qa[i][3];
		fout << " | " << (qa[i][5] == 1 ? "Correct" : "Wrong") << '\n';
		totalCorrect += qa[i][5];
	}

	fout << "\nScore: " << totalCorrect << "/20\n";
	fout << "Total DojoPoints after this attempt: " << djp << "\n";
	fout.close();		// close file stream
	delete [] filename;		// free dynamic memory

	return;
}

// function for obtaining current date
void get_date(char *dateArr)		// function header
{
	time_t now;
	now = time(NULL);

	if (now != -1)		// only format if time() succeeded
	{
		strftime(dateArr, MAX_TIMESTAMP, "%y%m%d%H%M%S", gmtime(&now));		// format timestamp
	}
}

// function for logging into programme
bool login(ifstream &in)		// function header
{
	string uname, pword;		// declare variable
	short found = 0;		// declare variable
	userDetails temp;		// local temp user record for reading file rows
	
	in.clear();		// clear fail and eof
	in.seekg(0, ios::beg);		// return FP to start of life
	
	cout << "Please enter your username:\n";
	cin >> uname;		// read user input
	cout << "Please enter your password:\n";
	cin >> pword;		// read user input

// read each row and test credentials
short row = 0;		// file row counter (0 = first line in users.txt)

while(in >> temp.userFirstName >> temp.userUserName >> temp.userPassword >> temp.userLevel		// repeat while reading temporary file
        >> temp.userMaxNum >> temp.userTableNum >> temp.userDojoPoints >> temp.userTeacher
        >> temp.userClassRoom >> temp.userQuizType)
{
	if(uname == temp.userUserName && pword == temp.userPassword)
	{
		// copy matched row into the global currentUser record; assign values
		currentUser = temp;
		currentUser.userFileRow = row;
		found = 1;
		break;		// exit loop
	}
	row++;
}
	
	if(DEBUG) cout << "File row number:" << currentUser.userFileRow << endl;
	
	if(found == 1)
	{
		cout << "Login successful!\n";
		return true;
	}
	
	else
	{
		cout << "Username and password not found, please try again!\n";
	}
	return false;
}

// function for verifying if user input is a string
bool isString(const string &s)
{
	// letters only (A-Z / a-z)
	short i;		// declare variable
	if(s.size() == 0)
		return false;

	for(i = 0; i < (short)s.size(); i++)		// loop over range
	{
		if(!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z')))
			return false;
	}
	return true;
}

// function for displaying pupil quiz results
void showResults(short **qa)		// function header
{
	// variable declarations
	short i, totalCorrect = 0;
	short pts = 0;

	cout << "\nResults:\n";
	for(i = 0; i < NUM_QUESTIONS; i++)		// loop over range
	{
		// if row is unused (early exit / lives ended) stop printing
		if(qa[i][1] == 0)
			break;		// exit loop

		cout << "Q" << i + 1 << ". " << qa[i][0] << ' ';
		if (qa[i][1] == 1) cout << "+ ";
		else if (qa[i][1] == 2) cout << "- ";
		else if (qa[i][1] == 3) cout << "* ";
		else if (qa[i][1] == 4) cout << "/ ";
		cout << qa[i][2] << " = " << qa[i][4] << " | Your answer: ";
		cout << qa[i][3];
		cout << " | " << (qa[i][5] == 1 ? "Correct" : "Wrong") << '\n';

		totalCorrect += qa[i][5];
	}

	cout << "\nYou got " << totalCorrect << "/20 correct.\n";

	// award points
	if (totalCorrect >= 10 && totalCorrect <= 12) pts = 1;
	else if (totalCorrect >= 13 && totalCorrect <= 17) pts = 2;
	else if (totalCorrect >= 18 && totalCorrect <= 20) pts = 3;

	currentUser.userDojoPoints += pts;
	cout << "DojoPoints earnt this attempt: " << pts << endl;
	cout << "Total DojoPoints: " << currentUser.userDojoPoints << endl;

	return;
}

// function for changing user details in the txt file
void updateCurrentUser()		// function header
{
	// read all users, update the matching username, then rewrite users.txt
	ifstream fin("users.txt", ios::in);
	userDetails temp;
	vector<userDetails> allUsers;
	short i = 0;		// declare variable
	short found = 0;		// declare variable

	if(fin.fail())
	{
		cout << "Error opening users file for update!\n";
		return;	
	}

	while(fin >> temp.userFirstName >> temp.userUserName >> temp.userPassword >> temp.userLevel		// repeat while condition true
	          >> temp.userMaxNum >> temp.userTableNum >> temp.userDojoPoints >> temp.userTeacher
	          >> temp.userClassRoom >> temp.userQuizType)
	{
		temp.userFileRow = i;

		// match by username; crossrefernce temp with currentUser
		if(temp.userUserName == currentUser.userUserName)
		{
			temp.userFirstName = currentUser.userFirstName;
			temp.userPassword = currentUser.userPassword;
			temp.userLevel = currentUser.userLevel;
			temp.userMaxNum = currentUser.userMaxNum;
			temp.userTableNum = currentUser.userTableNum;
			temp.userDojoPoints = currentUser.userDojoPoints;
			temp.userTeacher = currentUser.userTeacher;
			temp.userClassRoom = currentUser.userClassRoom;
			temp.userQuizType = currentUser.userQuizType;
			found = 1;
		}

		allUsers.push_back(temp);		// append to vector
		i++;
	}
	fin.close();		// close file stream
	
	if(found == 0)
	{
		cout << "Warning: could not find current user in users.txt to update!\n";
		return;
	}

	writeDataToFile(allUsers);
	return;
}


// function for displaying txt file contents
void displayFileContents(const string &fileName)		// function header
{
	// display the contents of the text file to the console
	ifstream fin;
	string line;		// declare variable

	fin.open(fileName.c_str(), ios::in);		// open file stream
	if(fin.fail())
	{
		cout << "Cannot open file!\n";
		return;
	}

	while(getline(fin, line))		// repeat while there are still lines to read
		cout << line << endl;

	fin.close();		// close file stream
	return;
}

// function for obtaining score from attempt file
short extractScore(const string &fileName)		// function header
{
	// read the file and return X, or -1 if not found
	ifstream fin;
	string line;		// declare variable
	short score = -1;		// declare variable

	fin.open(fileName.c_str(), ios::in);		// open file stream
	if(fin.fail())
		return -1;		// return result

	while(getline(fin, line))		// repeat while there are still lines to read
	{
		if (line.substr(0, currentUser.userFirstName.size()) == currentUser.userFirstName)
		{
			for(short i = 0; i < (short)line.size(); i++)		// loop over range
			{
				if(line[i] >= '0' && line[i] <= '9')
				{
					score = 0;
					while(i < (short)line.size() && line[i] >= '0' && line[i] <= '9')		// repeat while condition true
					{
						score = score * 10 + (line[i] - '0');
						i++;
					}
					break;		// exit loop
				}
			}
		}
	}
	
	fin.close();		// close file stream
	return score;		// return result
}

// function for unique timestamp ID
string extractTimestamp(const string &fileName, const string &pupilName)
{
    string prefix = pupilName + "-";

    // Prefix must start at position 0
    if (fileName.find(prefix) != 0)
        return "";

    size_t firstDash = fileName.find('-', 0);
    if (firstDash >= fileName.size())
        return "";

    size_t secondDash = fileName.find('-', firstDash + 1);
    if (secondDash >= fileName.size())
        return "";

    return fileName.substr(firstDash + 1, secondDash - firstDash - 1);
}

// function for creating a list of attempts of each student
void buildAttemptList(const string &studentName, vector<string> &attemptFiles, vector<string> &attemptTimes, vector<short> &attemptScores)
{
	// Build lists of quiz attempt files for a given pupil (most recent first).
	attemptFiles.clear();
	attemptTimes.clear();
	attemptScores.clear();

	// Generate a temporary listing file, then delete it.
	const char *TEMP_LIST = "tmp_attempts_list.txt";		// declare variable
	system("dir /b *.txt > tmp_attempts_list.txt");		// list all .txt files in current directory and write the filenames into tmp_attempts_list.txt.
	ifstream fin(TEMP_LIST, ios::in);
	if(fin.fail())
		return;

	string fnm;		// declare variable
	while (getline(fin, fnm))		// repeat while condition true
	{
	    // check all rejection conditions first
	    bool valid = true;		// declare variable
	
	    if (fnm == "users.txt" || fnm == TEMP_LIST)
	        valid = false;
	
	    if (fnm.size() < 4)
	        valid = false;
	
	    if (fnm.size() >= 4 && fnm.substr(fnm.size() - 4, 4) != ".txt")
	        valid = false;
	
	    string ts = extractTimestamp(fnm, studentName);
	    if (ts == "")
	        valid = false;
	
	    if (valid)
	    {
	        short sc = extractScore(fnm);
	        if (sc < 0)
	            sc = 0;
	
			// append to vector
	        attemptFiles.push_back(fnm);
	        attemptTimes.push_back(ts);
	        attemptScores.push_back(sc);
	    }
	}
	fin.close();		// close file stream

	remove("tmp_attempts_list.txt");	// 	 delete the temporary file from disk

	// sort by timestamp
	for(short a = 0; a < (short)attemptTimes.size(); a++)		// loop over range
	{
		for(short b = a + 1; b < (short)attemptTimes.size(); b++)		// loop over range
		{
			if(attemptTimes[a] < attemptTimes[b])
			{
				string t = attemptTimes[a];
				attemptTimes[a] = attemptTimes[b];
				attemptTimes[b] = t;

				string f = attemptFiles[a];
				attemptFiles[a] = attemptFiles[b];
				attemptFiles[b] = f;

				short s = attemptScores[a];
				attemptScores[a] = attemptScores[b];
				attemptScores[b] = s;
			}
		}
	}
	return;
}

// function for viewing quiz attempts of each student
void viewStudentQuizAttempts(const vector<userDetails> &users)		// function header
{
	// Teacher option: select a pupil, list their attempts, and display one attempt file
	vector<userDetails> pupils;
	vector<string> attemptFiles;
	vector<string> attemptTimes;
	vector<short> attemptScores;
	short i;		// declare variable

	// only pupils of this specific teacher
	for(i = 0; i < (short)users.size(); i++)		// loop over range
	{
		if(users[i].userLevel == 2 && users[i].userTeacher == currentUser.userUserName)
			pupils.push_back(users[i]);		// append to vector
	}

	if(pupils.size() == 0)
	{
		cout << "No pupils found for this teacher!\n";
		return;
	}

	cout << "Please select a pupil:\n";
	for(i = 0; i < (short)pupils.size(); i++)
		cout << i + 1 << ". " << pupils[i].userFirstName << " (" << pupils[i].userUserName << ")\n";

	short choice = validationCheck();
	if(choice < 1 || choice > (short)pupils.size())
	{
		cout << "Invalid selection!\n";
		return;
	}

	string selectedName = pupils[choice - 1].userFirstName;
	buildAttemptList(selectedName, attemptFiles, attemptTimes, attemptScores);

	if(attemptFiles.size() == 0)
	{
		cout << "No attempts found for " << selectedName << ".\n";
		return;
	}

	cout << "\nAttempts for " << selectedName << " (most recent first):\n";
	for(i = 0; i < (short)attemptFiles.size(); i++)		// loop over range
		cout << i + 1 << ". " << attemptTimes[i] << " | Score: " << attemptScores[i] << "/20 | " << attemptFiles[i] << '\n';

	cout << "\nSelect an attempt number to view:\n";
	short attemptChoice = validationCheck();		// declare variable
	if(attemptChoice == 999)
		return;

	if(attemptChoice < 1 || attemptChoice > (short)attemptFiles.size())
	{
		cout << "Invalid selection!\n";
		return;
	}

	cout << "\n----- QUIZ ATTEMPT -----\n\n";
	displayFileContents(attemptFiles[attemptChoice - 1]);
	return;
}

// function for viewing indidvidual student statistics (attempt count, best, worst & average)
void viewStudentStatistics(const vector<userDetails> &users)		// function header
{
	// Show statistics for a selected pupil
	vector<userDetails> pupils;
	vector<string> attemptFiles;
	vector<string> attemptTimes;
	vector<short> attemptScores;
	short i;		// declare variable

	for(i = 0; i < (short)users.size(); i++)		// loop over range
	{
		if(users[i].userLevel == 2 && users[i].userTeacher == currentUser.userUserName)		// decision check
			pupils.push_back(users[i]);		// append to vector
	}

	if(pupils.size() == 0)
	{
		cout << "No pupils found for this teacher!\n";
		return;
	}

	cout << "Select a pupil:\n";
	for(i = 0; i < (short)pupils.size(); i++)
		cout << i + 1 << ". " << pupils[i].userFirstName << " (" << pupils[i].userUserName << ") | DojoPoints: " << pupils[i].userDojoPoints << '\n';

	short choice = validationCheck();		// declare variable
	if(choice < 1 || choice > (short)pupils.size())
	{
		cout << "Invalid selection!\n";
		return;
	}

	// variable declarations
	string selectedName = pupils[choice - 1].userFirstName;
	buildAttemptList(selectedName, attemptFiles, attemptTimes, attemptScores);
	short count = (short)attemptFiles.size();
	short total = 0;
	short best = -1;
	short worst = 21;

	for(i = 0; i < count; i++)		// loop over range
	{
		short sc = attemptScores[i];		// declare variable
		total += sc;
		if(sc > best) best = sc;
		if(sc < worst) worst = sc;
	}

	cout << "\nStudent statistics for " << selectedName << ":\n";
	cout << "Attempts: " << count << '\n';

	if(count > 0)
	{
		cout << "Best score: " << best << "/20\n";
		cout << "Worst score: " << worst << "/20\n";
		cout << "Average score: " << total / count << "/20\n";
	}
	
	cout << "DojoPoints: " << pupils[choice - 1].userDojoPoints << '\n';
	return;
}

// function for viewing overall class statistics
void viewClassStatistics(const vector<userDetails> &users)		// function header
{
	// class overview for pupils; declare variables
	short i;
	short pupilCount = 0;
	short totalDojo = 0;
	short bestDojo = -1;
	short worstDojo = 32767;
	cout << "\nClass statistics for teacher: " << currentUser.userUserName << "\n\n";

	for(i = 0; i < (short)users.size(); i++)		// loop over range
	{
		if(users[i].userLevel == 2 && users[i].userTeacher == currentUser.userUserName)
		{
			pupilCount++;
			totalDojo += users[i].userDojoPoints;

			if(users[i].userDojoPoints > bestDojo)
				bestDojo = users[i].userDojoPoints;
			if(users[i].userDojoPoints < worstDojo)
				worstDojo = users[i].userDojoPoints;

			cout << pupilCount << ". " << users[i].userFirstName
			     << " (" << users[i].userUserName << ")"
			     << " | DojoPoints: " << users[i].userDojoPoints << "\n";
		}
	}

	if(pupilCount == 0)
	{
		cout << "No pupils found for this teacher!\n";
		return;
	}

	cout << "\nTotal pupils: " << pupilCount << '\n';
	cout << "Average DojoPoints: " << totalDojo / pupilCount << '\n';
	cout << "Highest DojoPoints: " << bestDojo << '\n';
	cout << "Lowest DojoPoints: " << worstDojo << '\n';
	return;
}