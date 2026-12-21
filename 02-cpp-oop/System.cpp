#include "System.h"      // project header file

using namespace std;      // use standard namespace

System::System()      // default constructor for initialising current user parametres
{
	currentUser.userFirstName = "";
	currentUser.userUserName = "";
	currentUser.userPassword = "";
	currentUser.userTeacher = "";
	currentUser.userLevel = 0;
	currentUser.userMaxNum = 0;
	currentUser.userTableNum = 0;
	currentUser.userDojoPoints = 0;
	currentUser.userClassRoom = 0;
	currentUser.userQuizType = 0;
	currentUser.userFileRow = 0;
}

bool System::login(ifstream &fin)      // authenticate the user from txt file
{
	string uname, pword;
	userDetails temp;      // a temporary structure used while reading the file
	short row = 0;      // row counter to track user's position in file, initialised to 0

	cout << "Please enter your username:\n";
	cin >> uname;
	cout << "Please enter your password:\n";
	cin >> pword;

	fin.clear();
	fin.open("users.txt", ios::in);      // open users file for reading
	if (fin.fail())      // check whether opening file failed
	{
		cout << "Error opening users file!" << endl;
		return false;
	}

	while (fin >> temp.userFirstName >> temp.userUserName >>
	       temp.userPassword >> temp.userLevel >> temp.userMaxNum >>
	       temp.userTableNum >> temp.userDojoPoints >> temp.userTeacher >>
	       temp.userClassRoom >> temp.userQuizType)      // read one row at a time
	{
		temp.userFileRow = row;      // store file row number in temporary structure

		if (uname == temp.userUserName && pword == temp.userPassword)      // check user credentials
		{
			currentUser = temp;      // copy matched record into currentUser
			fin.close();
			cout << "Login successful!\n";
			return true;      // success!
		}
		row++;
	}

	fin.close();      // otherwise, close the file if no match was found
	cout << "Username and password not found, please try again!\n";
	return false;
}

short System::validateNumEntry(short mn, short mx)      // validate menu choice within range
{
	short choice;

	while ((cout << "Enter choice: " && !(cin >> choice)) || cin.peek() != '\n' || choice < mn || choice > mx)      // fail if...
	{
		if (cin.fail())      // ...input type was invalid
			cout << "That's not a valid input. Try again!\n";
		else if (choice < mn || choice > mx)      // ...numeric value is out of range
			cout << "The choice must be a number between " << mn << " and "
			     << mx << ". Try again!\n";
		else      // ...or any other invalid case
			cout << "That's not a valid input. Try again!\n";

		cin.clear();      // clear fail state from IS
		cin.ignore(numeric_limits<streamsize>::max(), '\n');      // discard the remaining characters on the input line
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');      // remove newline after a valid input
	return choice;
}

short System::validationCheck()      // validate regular quiz entry
{
	short num;

	while ((cout << ">> " && !(cin >> num)) || cin.peek() != '\n')
	{
		cout << "Invalid: non-numeric entry!\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return num;
}

char System::validationCheckMCQ()      // validate MCQ entry
{
	string input;      // a string used so "999" can also be accepted here

	while ((cout << "Pick a, b, c, d (or 999 to quit): " && !(cin >> input)) || cin.peek() != '\n' || !(input == "999" || input == "a" || input == "b" || input == "c" || input == "d"))      // reject values outside allowed options
	{
		cout << "That's not a valid input. Try again!\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	if (input == "999") return '9';      // convert the "999" quit option to a sentinel character
	return input[0];      // return selected MCQ option
}

short System::initialMenu()      // select correct menu forthe current user
{
	if (currentUser.userLevel == 1)      // if the current user is a teacher...
		return teacherMenu();      // ...teacher menu is required
	else      // ...otherwise, treat as a pupil
		return pupilMenu();
}

short System::pupilMenu()      // display pupil menu
{
	cout << "Please choose from the options below:\n";
	cout << "1. Learn tables\n";
	cout << "2. Take quiz\n";
	cout << "3. Quit\n";

	return validateNumEntry(1, 3);      // validate selection (in the range of 1 to 3)
}

short System::teacherMenu()      // display teacher menu
{
	cout << "1. Manage Users\n";
	cout << "2. View student quiz attempts\n";
	cout << "3. View class statistics\n";
	cout << "4. View student statistics\n";
	cout << "5. Exit programme\n";

	return validateNumEntry(1, 5);      // validate selection (in the range of 1 to 5)
}

short System::manageUsersMenu()      // manage users submenu
{
	cout << "1. Edit user\n";
	cout << "2. Add user\n";
	cout << "3. Remove user\n";

	return validateNumEntry(1, 3);      // validate selection
}

bool System::isString(const string &s)      // ensure thatthe string contains letters only!
{
	short i;

	if (s.size() == 0) return false;

	for (i = 0; i < (short)s.size(); i++)      // examine each character
	{
		if (!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z')))
			return false;
	}

	return true;      // success!
}

// System accesor functions (inline)
string System::getFirstName() const { return currentUser.userFirstName; }
string System::getUserName() const { return currentUser.userUserName; }
string System::getPassword() const { return currentUser.userPassword; }
string System::getTeacher() const { return currentUser.userTeacher; }
short System::getLevel() const { return currentUser.userLevel; }
short System::getMaxNum() const { return currentUser.userMaxNum; }
short System::getTableNum() const { return currentUser.userTableNum; }
short System::getDojoPoints() const { return currentUser.userDojoPoints; }
short System::getClassRoom() const { return currentUser.userClassRoom; }
short System::getQuizType() const { return currentUser.userQuizType; }
short System::getFileRow() const { return currentUser.userFileRow; }