#include "Teacher.h"      // project header file

using namespace std;      // use standard namespace

Teacher::Teacher() { yearsOfService = 0; }      // default constructor, initialises years of service to zero
Teacher::Teacher(short) { yearsOfService = 0; }      // constructor, with a size hint parameter (also sets years of service to zero first)

void Teacher::setCurrentUser(System *s)      // copy the details of the currently logged-in user from the system object (using de-refrecning/ arrow operators)
{
	currentUser.userFirstName = s->getFirstName();
	currentUser.userUserName = s->getUserName();
	currentUser.userPassword = s->getPassword();
	currentUser.userTeacher = s->getTeacher();
	currentUser.userLevel = s->getLevel();
	currentUser.userMaxNum = s->getMaxNum();
	currentUser.userTableNum = s->getTableNum();
	currentUser.userDojoPoints = s->getDojoPoints();
	currentUser.userClassRoom = s->getClassRoom();
	currentUser.userQuizType = s->getQuizType();
	currentUser.userFileRow = s->getFileRow();
}

void Teacher::addRow(userDetails &t) { classGroup.push_back(t); }      // append a user record to the classGroup vector

void Teacher::loadUsersFromFile()      // load all users into classGroup vector
{
	ifstream fin("users.txt", ios::in);      // open users file for reading
	userDetails temp;      // temporary structure used for reading rows
	short row = 0;      // row counter

	classGroup.clear();      // remove previous vector contents

	// TRY CATCH BLOCK EXCEPTION HANDLING
	try      // #1 (reading from file)
	{
		if (fin.fail()) throw "Error opening users file for reading!";      // raise an error if the input file cannot be opened!

		while (fin >> temp.userFirstName >> temp.userUserName >>
		       temp.userPassword >> temp.userLevel >> temp.userMaxNum >>
		       temp.userTableNum >> temp.userDojoPoints >> temp.userTeacher >>
		       temp.userClassRoom >> temp.userQuizType)      // read one full user record at a time
		{
			temp.userFileRow = row;      // store the row number into the structure
			classGroup.push_back(temp);      // add a record to the vector
			row++;
		}

		fin.close();      // close file after loading all users
	}
	catch (const char *msg)      // reading from file exception handling
	{
		cout << msg << endl;      // display error message
	}
}

void Teacher::writeUsersToFile()      // save vector contents back to users file
{
	ofstream fout("users.txt", ios::out);      // open users file for writing
	short i;

	try      // try catch block exception handling #2 (writing to file)
	{
		if (fout.fail()) throw "Error opening users file for writing!";      // raise an error if the output file cannot be opened!

		for (i = 0; i < (short)classGroup.size(); i++)      // loop through all user records
		{
			// write one full user record
			fout << classGroup[i].userFirstName << ' '
			     << classGroup[i].userUserName << ' '
			     << classGroup[i].userPassword << ' ' << classGroup[i].userLevel
			     << ' ' << classGroup[i].userMaxNum << ' '
			     << classGroup[i].userTableNum << ' '
			     << classGroup[i].userDojoPoints << ' '
			     << classGroup[i].userTeacher << ' '
			     << classGroup[i].userClassRoom << ' '
			     << classGroup[i].userQuizType;

			if (i < (short)classGroup.size() - 1) fout << endl;      // avoid extra newline after final row!
		}

		fout.close();      // close file after saving
		cout << "Users saved to file successfully!\n";
	}
	catch (const char *msg)      // writing to file exception handling
	{
		cout << msg << endl;
	}
}

void Teacher::printClassDetails() const      // display all user details for checking
{
	short i;

	for (i = 0; i < (short)classGroup.size(); i++)
	{
		cout << "Row " << i + 1 << ": " << classGroup[i].userFirstName << " "
		     << classGroup[i].userUserName << " " << classGroup[i].userPassword
		     << " " << classGroup[i].userLevel << " "
		     << classGroup[i].userMaxNum << " " << classGroup[i].userTableNum
		     << " " << classGroup[i].userDojoPoints << " "
		     << classGroup[i].userTeacher << " " << classGroup[i].userClassRoom
		     << " " << classGroup[i].userQuizType << endl;
	}
}

// teacher accessor functions (inline), return parameters from selected row
string Teacher::getFirstName(short i) const { return classGroup[i].userFirstName; }
string Teacher::getUserName(short i) const { return classGroup[i].userUserName; }
string Teacher::getPassword(short i) const { return classGroup[i].userPassword; }
string Teacher::getTeacher(short i) const { return classGroup[i].userTeacher; }
short Teacher::getLevel(short i) const { return classGroup[i].userLevel; }
short Teacher::getMaxNum(short i) const { return classGroup[i].userMaxNum; }
short Teacher::getTableNum(short i) const { return classGroup[i].userTableNum; }
short Teacher::getDojoPoints(short i) const { return classGroup[i].userDojoPoints; }
short Teacher::getClassRoom(short i) const { return classGroup[i].userClassRoom; }
short Teacher::getQuizType(short i) const { return classGroup[i].userQuizType; }
short Teacher::getRows() const { return (short)classGroup.size(); }

void Teacher::editUser(short r)      // edit selected user record
{
	try      // try catch block exception handling #3 (user edit index)
	{
		if (r < 0 || r >= (short)classGroup.size()) throw -1;      // raise simple exception for invalid index error

		cout << "Editing user: " << classGroup.at(r).userFirstName << " (" << classGroup.at(r).userUserName << ")\n";

		cout << "Enter new first name: ";
		cin >> classGroup.at(r).userFirstName;

		cout << "Enter new username: ";
		cin >> classGroup.at(r).userUserName;

		cout << "Enter new password: ";
		cin >> classGroup.at(r).userPassword;

		cout << "Enter new level (current " << classGroup.at(r).userLevel << "): ";
		classGroup.at(r).userLevel = validationCheck();

		cout << "Enter new max number (current " << classGroup.at(r).userMaxNum << "): ";
		classGroup.at(r).userMaxNum = validationCheck();

		cout << "Enter new table number (current " << classGroup.at(r).userTableNum << "): ";
		classGroup.at(r).userTableNum = validationCheck();

		cout << "Enter new dojo points (current " << classGroup.at(r).userDojoPoints << "): ";
		classGroup.at(r).userDojoPoints = validationCheck();

		cout << "Enter new teacher username: ";
		cin >> classGroup.at(r).userTeacher;

		cout << "Enter new classroom number (current " << classGroup.at(r).userClassRoom << "): ";
		classGroup.at(r).userClassRoom = validationCheck();

		cout << "Enter new quiz type (current " << classGroup.at(r).userQuizType << "): ";
		classGroup.at(r).userQuizType = validationCheck();
	}
	catch (int e)      // invalid index error handling
	{
		if (e == -1) cout << "Invalid user index!\n";
	}
}

void Teacher::addUser()      // add new user record
{
	userDetails temp;      // temporary structure for new user details

	cout << "Enter first name: ";
	cin >> temp.userFirstName;

	cout << "Enter username: ";
	cin >> temp.userUserName;
	while (!isString(temp.userUserName))
	{
		cout << "Invalid username. Letters only.\n";
		cout << "Enter username: ";
		cin >> temp.userUserName;
	}

	cout << "Enter password: ";
	cin >> temp.userPassword;

	cout << "Enter level (1 = teacher, 2 = pupil): ";
	temp.userLevel = validationCheck();

	cout << "Enter max number: ";
	temp.userMaxNum = validationCheck();

	cout << "Enter table number: ";
	temp.userTableNum = validationCheck();

	cout << "Enter dojo points: ";
	temp.userDojoPoints = validationCheck();

	cout << "Enter teacher username: ";
	cin >> temp.userTeacher;

	cout << "Enter classroom number: ";
	temp.userClassRoom = validationCheck();

	cout << "Enter quiz type: ";
	temp.userQuizType = validationCheck();

	temp.userFileRow = (short)classGroup.size();
	classGroup.push_back(temp);

	cout << "User added successfully!\n";
}

void Teacher::removeUser(short r)      // remove selected user record
{
	short i;

	try      // try catch block exception handling #4 (user removal index)
	{
		if (r < 0 || r >= (short)classGroup.size()) throw -1;      // raise simple exception for invalid index

		classGroup.erase(classGroup.begin() + r);      // remove selected row from vector

		for (i = 0; i < (short)classGroup.size(); i++)      // rebuild row numbers after removal
			classGroup[i].userFileRow = i;      // assign new row number

		cout << "User removed successfully!\n";
	}
	catch (int e)      // invalid index error handling
	{
		if (e == -1) cout << "Invalid user index!\n";
	}
}

void Teacher::displayFileContents(const string &fileName)      // display txt file, line by line
{
	ifstream fin(fileName.c_str(), ios::in);
	string line;

	if (fin.fail())
	{
		cout << "Cannot open file!\n";
		return;
	}

	while (getline(fin, line)) cout << line << endl;

	fin.close();
}

short Teacher::extractScore(const string &fileName)      // extract score value from attempts file
{
	ifstream fin(fileName.c_str(), ios::in);
	string line;
	short score = -1;

	if (fin.fail()) return -1;

	while (getline(fin, line))
	{
		if (line.find("Score: ") == 0)      // if line starts with score heading
		{
			for (short i = 0; i < (short)line.size(); i++)      // scan each character
			{
				if (line[i] >= '0' && line[i] <= '9')      // when first digit is found
				{
					score = 0;      // start building score
					while (i < (short)line.size() && line[i] >= '0' && line[i] <= '9')      // continue while characters are digits
					{
						score = score * 10 + (line[i] - '0');      // convert char digit to integer
						i++;
					}
					break;
				}
			}
		}
	}

	fin.close();
	return score;      // return extracted score
}

string Teacher::extractTimestamp(const string &fileName,      // extract timestamp from attempt filename
                                 const string &pupilName)
{
	string prefix = pupilName + "-";      // string for expected filename prefix based on pupil name
	size_t firstDash, secondDash;      // positions of dashes in the filename

	if (fileName.find(prefix) != 0) return "";      // reject file if it does not begin with pupil name

	firstDash = fileName.find('-', 0);      // find first dash
	if (firstDash >= fileName.size()) return "";

	secondDash = fileName.find('-', firstDash + 1);      // find second dash
	if (secondDash >= fileName.size()) return "";

	return fileName.substr(firstDash + 1, secondDash - firstDash - 1);      // return timestamp substring
}

void Teacher::buildAttemptList(const string &studentName,
                               vector<string> &attemptFiles,
                               vector<string> &attemptTimes,
                               vector<short> &attemptScores)      // build list of attempt files for selected pupil
{
	const char *TEMP_LIST = "tmp_attempts_list.txt";      // temporary file holding directory listing
	ifstream fin;
	string fnm;      // current filename from directory list
	short a, b;      // shorts for loop counters used for sorting

	// empty vectors before buildng a new list
	attemptFiles.clear();
	attemptTimes.clear();
	attemptScores.clear();

	system("dir /b *.txt > tmp_attempts_list.txt");      // create a temporary list of txt files in directory

	fin.open(TEMP_LIST, ios::in);      // open temporary list file
	if (fin.fail()) return;

	while (getline(fin, fnm))      // read one filename per line
	{
		bool valid = true;      // assume filename is valid until rejected
		string ts;      // the timestamp extracted from filename

		if (fnm == "users.txt" || fnm == TEMP_LIST)      // reject users file and temp list file
			valid = false;

		if (fnm.size() < 4) valid = false;      // reject bad .txt filenames
		if (fnm.size() >= 4 && fnm.substr(fnm.size() - 4, 4) != ".txt")
			valid = false;      // reject files without .txt ending

		ts = extractTimestamp(fnm, studentName);      // attempt to extract a timestamp
		if (ts == "") valid = false;      // reject if the timestamp format does not match

		if (valid)      // if the file passed all checks
		{
			short sc = extractScore(fnm);      // extract score from attempt file
			if (sc < 0) sc = 0;      // replace invalid score with zero

			attemptFiles.push_back(fnm);
			attemptTimes.push_back(ts);
			attemptScores.push_back(sc);
		}
	}

	fin.close();      // close temporary list file...
	remove(TEMP_LIST);      // ...then delete it

	for (a = 0; a < (short)attemptTimes.size(); a++)
	{
		for (b = a + 1; b < (short)attemptTimes.size(); b++)
		{
			if (attemptTimes[a] < attemptTimes[b])
			{
				string tempTime = attemptTimes[a];
				attemptTimes[a] = attemptTimes[b];
				attemptTimes[b] = tempTime;

				string tempFile = attemptFiles[a];
				attemptFiles[a] = attemptFiles[b];
				attemptFiles[b] = tempFile;

				short tempScore = attemptScores[a];
				attemptScores[a] = attemptScores[b];
				attemptScores[b] = tempScore;
			}
		}
	}
}

void Teacher::viewStudentQuizAttempts()      // display available attempt files for a selected pupil
{
	vector<userDetails> pupils;
	vector<string> attemptFiles;
	vector<string> attemptTimes;
	vector<short> attemptScores;
	short i;
	short choice;
	short attemptChoice;
	string selectedName;

	for (i = 0; i < (short)classGroup.size(); i++)      // scan all user records
	{
		if (classGroup[i].userLevel == 2 && classGroup[i].userTeacher == currentUser.userUserName)      // pupil only and assigned to current teacher
			pupils.push_back(classGroup[i]);      // add to pupil list
	}

	if (pupils.size() == 0)      // if teacher has no pupils
	{
		cout << "No pupils found for this teacher!\n";
		return;
	}

	cout << "Please select a pupil:\n";
	for (i = 0; i < (short)pupils.size(); i++)
		cout << i + 1 << ". " << pupils[i].userFirstName << " (" << pupils[i].userUserName << ")\n";

	choice = validateNumEntry(1, (short)pupils.size());
	selectedName = pupils[choice - 1].userFirstName;

	buildAttemptList(selectedName, attemptFiles, attemptTimes, attemptScores);      // gather attempt data

	if (attemptFiles.size() == 0)      // if selected pupil has no attempts...
	{
		cout << "No attempts found for " << selectedName << ".\n";
		return;
	}

	cout << "\nAttempts for " << selectedName << " (most recent first):\n";
	for (i = 0; i < (short)attemptFiles.size(); i++)
		cout << i + 1 << ". " << attemptTimes[i] << " | Score: " << attemptScores[i] << "/20 | " << attemptFiles[i] << '\n';

	cout << "\nSelect an attempt number to view:\n";
	attemptChoice = validateNumEntry(1, (short)attemptFiles.size());

	cout << "\n----- QUIZ ATTEMPT -----\n\n";
	displayFileContents(attemptFiles[attemptChoice - 1]);
}

void Teacher::viewStudentStatistics()      // display stats for a selected pupil
{
	vector<userDetails> pupils;
	vector<string> attemptFiles;
	vector<string> attemptTimes;
	vector<short> attemptScores;
	short i;
	short choice;
	short count;
	short total = 0;
	short best = -1;
	short worst = 21;
	string selectedName;

	for (i = 0; i < (short)classGroup.size(); i++)      // scan all user records
	{
		if (classGroup[i].userLevel == 2 && classGroup[i].userTeacher == currentUser.userUserName)      // pupil only and assigned to current teacher
			pupils.push_back(classGroup[i]);      // add to pupil list
	}

	if (pupils.size() == 0)      // if teacher has no pupils
	{
		cout << "No pupils found for this teacher!\n";
		return;
	}

	cout << "Select a pupil:\n";
	for (i = 0; i < (short)pupils.size(); i++)
		cout << i + 1 << ". " << pupils[i].userFirstName << " (" << pupils[i].userUserName << ") | DojoPoints: " << pupils[i].userDojoPoints << '\n';

	choice = validateNumEntry(1, (short)pupils.size());
	selectedName = pupils[choice - 1].userFirstName;

	buildAttemptList(selectedName, attemptFiles, attemptTimes, attemptScores);      // gather attempt data
	count = (short)attemptFiles.size();      // count attempts

	for (i = 0; i < count; i++)      // loop through scores
	{
		short sc = attemptScores[i];      // current score
		total += sc;      // add to total
		if (sc > best) best = sc;      // update highest score
		if (sc < worst) worst = sc;      // update lowest score
	}

	cout << "\nStudent statistics for " << selectedName << ":\n";
	cout << "Attempts: " << count << '\n';

	if (count > 0)      // only display detailed stats if attempts exist
	{
		cout << "Best score: " << best << "/20\n";      // display best score
		cout << "Worst score: " << worst << "/20\n";      // display worst score
		cout << "Average score: " << total / count << "/20\n";      // display integer average
	}

	cout << "DojoPoints: " << pupils[choice - 1].userDojoPoints << '\n';      // display current dojo points
}

void Teacher::viewClassStatistics()      // display overall class stats
{
	short i;
	short pupilCount = 0;
	short totalDojo = 0;
	short bestDojo = -1;
	short worstDojo = 32767;

	cout << "\nClass statistics for teacher: " << currentUser.userUserName << "\n\n";

	for (i = 0; i < (short)classGroup.size(); i++)
	{
		if (classGroup[i].userLevel == 2 && classGroup[i].userTeacher == currentUser.userUserName)
		{
			pupilCount++;
			totalDojo += classGroup[i].userDojoPoints;      // add dojo points to total

			if (classGroup[i].userDojoPoints > bestDojo)
				bestDojo = classGroup[i].userDojoPoints;      // update highest dojo point value
			if (classGroup[i].userDojoPoints < worstDojo)
				worstDojo = classGroup[i].userDojoPoints;      // update lowest dojo point value

			cout << pupilCount << ". " << classGroup[i].userFirstName << " (" << classGroup[i].userUserName << ") | DojoPoints: " << classGroup[i].userDojoPoints << "\n";
		}
	}

	if (pupilCount == 0)
	{
		cout << "No pupils found for this teacher!\n";
		return;
	}

	cout << "\nTotal pupils: " << pupilCount << '\n';
	cout << "Average DojoPoints: " << totalDojo / pupilCount << '\n';
	cout << "Highest DojoPoints: " << bestDojo << '\n';
	cout << "Lowest DojoPoints: " << worstDojo << '\n';
}

// OVERLOADED OPERATORS
Teacher &Teacher::operator+=(short yrs)      // overloaded += operator
{
	yearsOfService += yrs;      // add supplied years to the current total
	return *this;      // return current object (by reference)
}

bool Teacher::operator==(const Teacher &rhs) const      // overloaded == operator
{
	return yearsOfService == rhs.yearsOfService;      // compare years of service between teachers
}

istream &operator>>(istream &in, Teacher &t)      // overloaded input operator
{
	cout << "Enter years of service: ";      // prompt for value
	in >> t.yearsOfService;      // read years of service from input stream
	return in;      // return input stream
}

ostream &operator<<(ostream &out, const Teacher &t)      // overloaded output operator
{
	out << "Years of service: " << t.yearsOfService;      // write years of service value to output stream
	return out;      // return output stream
}