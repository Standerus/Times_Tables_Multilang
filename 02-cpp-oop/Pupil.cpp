#include "Pupil.h"      // project header file

using namespace std;      // use standard namespace

const short NUM_QUESTIONS = 20;
const short MAX_TIMESTAMP = 13;

Pupil::Pupil()      // default constructor, allocates quiz results array
{
	short i, j;      // loop counters

	QUIZ_RESULTS = new short *[NUM_QUESTIONS];      // allocate rows for 2D results array
	for (i = 0; i < NUM_QUESTIONS; i++) QUIZ_RESULTS[i] = new short[6];      // allocate six columns per row

	for (i = 0; i < NUM_QUESTIONS; i++)      // loop through each row
	{
		for (j = 0; j < 6; j++) QUIZ_RESULTS[i][j] = 0;      // initialise each cell to zero
	}

	arithOp = 1;      // make the default arithmetic operator addition
	tableNum = 1;      // make the default table number 1
}

Pupil::~Pupil()      // destructor to release dynamic memory
{
	short i;      // loop counter

	for (i = 0; i < NUM_QUESTIONS; i++) delete[] QUIZ_RESULTS[i];      // free each row
	delete[] QUIZ_RESULTS;      // free top level results array
}

Pupil::Pupil(const Pupil &p)      // copy constructor to perform a deep copy
{
	short i, j;      // loop counters

	QUIZ_RESULTS = new short *[NUM_QUESTIONS];      // allocate rows for 2D results array
	for (i = 0; i < NUM_QUESTIONS; i++) QUIZ_RESULTS[i] = new short[6];      // allocate six columns per row

	for (i = 0; i < NUM_QUESTIONS; i++)      // loop through each row
	{
		for (j = 0; j < 6; j++) QUIZ_RESULTS[i][j] = p.QUIZ_RESULTS[i][j];      // copy each cell
	}

	arithOp = p.arithOp;      // copy selected arithmetic operator
	tableNum = p.tableNum;      // copy selected table number
	currentUser = p.currentUser;      // copy inherited current user record
}

void Pupil::setCurrentUser(System *s)      // copy logged-in user details from system object (using arrow operators)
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

void Pupil::print_array()      // display the contents of the 2D results array
{
	short i, j;

	for (i = 0; i < NUM_QUESTIONS; i++)
	{
		for (j = 0; j < 6; j++) cout << QUIZ_RESULTS[i][j] << '\t';
		cout << endl;
	}
	return;
}

void Pupil::chooseTableNum()      // allow pupil to choose table number
{
	cout << "Welcome " << currentUser.userFirstName
	     << "! Let's practice the times tables.\n";
	cout << "Please enter the table number you want to learn:\n";
	tableNum = validateNumEntry(1, currentUser.userMaxNum);
}

void Pupil::chooseArithOp()      // allow pupil to choose arithmetic operation
{
	cout << "Please choose from the options below:\n";
	cout << "1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n";
	arithOp = validateNumEntry(1, 4);
}

void Pupil::learnTables()      // run tables practice
{
	short i, ans;      // loop counter and pupil answer

	cout << "Learn the tables for " << tableNum << endl;

	switch (arithOp)      // choose learning mode based on selected operator
	{
		case 1:      // addition mode
			cout << "ADDITION TABLES\n";
			for (i = 0; i <= 12; i++)
			{
				cout << "What is " << tableNum << "+" << i << "?\n";
				ans = validationCheck();

				if (ans == tableNum + i)
					cout << "Correct, well done " << currentUser.userFirstName << "!\n";
				else if (ans > tableNum + i)
				{
					cout << "Hint: it's lower!\n";
					i--;
				}
				else
				{
					cout << "Hint: it's higher!\n";
					i--;
				}
			}
			break;

		case 2:      // subtraction mode
			cout << "SUBTRACTION TABLES\n";
			for (i = tableNum; i <= tableNum + 12; i++)
			{
				do
				{
					cout << "What is " << i << "-" << tableNum << "?\n";
					ans = validationCheck();

					if (ans == i - tableNum)
						cout << "Correct, well done "
						     << currentUser.userFirstName << "!\n";
					else if (ans > i - tableNum)
						cout << "Hint: it's lower!\n";
					else
						cout << "Hint: it's higher!\n";

				} while (ans != i - tableNum);
			}
			break;

		case 3:      // multiplication mode
			cout << "MULTIPLICATION TABLES\n";
			for (i = 0; i <= 12; i++)
			{
				do
				{
					cout << "What is " << tableNum << "x" << i << "?\n";
					ans = validationCheck();

					if (ans == tableNum * i)
						cout << "Correct, well done "
						     << currentUser.userFirstName << "!\n";
					else if (ans > tableNum * i)
						cout << "Hint: it's lower!\n";
					else
						cout << "Hint: it's higher!\n";

				} while (ans != tableNum * i);
			}
			break;

		case 4:      // division mode
			cout << "DIVISION TABLES\n";
			for (i = tableNum; i <= tableNum * 12; i += tableNum)
			{
				do
				{
					cout << "What is " << i << "/" << tableNum << "?\n";
					ans = validationCheck();

					if (ans == i / tableNum)
						cout << "Correct, well done " << currentUser.userFirstName << "!\n";
					else if (ans > i / tableNum)
						cout << "Hint: it's lower!\n";
					else
						cout << "Hint: it's higher!\n";

				} while (ans != i / tableNum);
			}
			break;

		default:
			cout << "Invalid learn tables option!\n";
	}
}

void Pupil::takeQuiz()      // run regular quiz mode
{
	short i, j;
	short operand1 = 0, rndArithOp = 0, operand2 = 0, actualAns = 0, userAns = 0, correct;
	short lives = 3;
	short consecutiveWrong = 0;
	short consecutiveCorrect = 0;
	short totalCorrect = 0;
	short pointsEarned = 0;

	for (i = 0; i < NUM_QUESTIONS; i++)
		for (j = 0; j < 6; j++) QUIZ_RESULTS[i][j] = 0;

	srand((unsigned)time(0));

	cout << "(Enter 999 to quit)\n";

	for (i = 0; i < NUM_QUESTIONS; i++)
	{
		correct = 0;
		rndArithOp = rand() % 4 + 1;

		switch (rndArithOp)
		{
			case 1:      // addition
				operand1 = rand() % currentUser.userMaxNum + 1;
				operand2 = rand() % 12 + 1;
				actualAns = operand1 + operand2;
				cout << "Q" << i + 1 << ". What is " << operand1 << " plus " << operand2 << "?\n";
				userAns = validationCheck();
				break;

			case 2:      // subtraction
				operand1 = rand() % currentUser.userMaxNum + 1;
				operand2 = rand() % 12 + 1;

				while (operand1 < operand2)      // ensure subtraction does not go negative
					operand1 = rand() % currentUser.userMaxNum + 1;      // regenerate first operand

				actualAns = operand1 - operand2;
				cout << "Q" << i + 1 << ". What is " << operand1 << " take away " << operand2 << "?\n";
				userAns = validationCheck();
				break;

			case 3:      // multiplication
				operand1 = rand() % currentUser.userMaxNum + 1;
				operand2 = rand() % 12 + 1;
				actualAns = operand1 * operand2;
				cout << "Q" << i + 1 << ". What is " << operand1 << " times " << operand2 << "?\n";
				userAns = validationCheck();
				break;

			case 4:      // division
			{
				short divisor = rand() % 12 + 1;
				short quotient = rand() % currentUser.userMaxNum + 1;
				operand2 = divisor;
				operand1 = divisor * quotient;      // generate divisible first operand
				actualAns = operand1 / operand2;
				cout << "Q" << i + 1 << ". What is " << operand1 << " divided by " << operand2 << "?\n";
				userAns = validationCheck();
				break;
			}
		}

		if (userAns == 999) break;

		if (actualAns == userAns) correct = 1;

		QUIZ_RESULTS[i][0] = operand1;
		QUIZ_RESULTS[i][1] = rndArithOp;
		QUIZ_RESULTS[i][2] = operand2;
		QUIZ_RESULTS[i][3] = userAns;
		QUIZ_RESULTS[i][4] = actualAns;
		QUIZ_RESULTS[i][5] = correct;

		if (correct == 1)      // if answer was correct
		{
			consecutiveCorrect++;      // increase correct streak
			consecutiveWrong = 0;      // reset wrong streak

			if (consecutiveCorrect == 2)      // if two correct answers in a row
			{
				if (lives < 3)      // only award extra life if below maximum
				{
					lives++;      // increase lives
					cout << "You've gained a life! Lives: " << lives << endl;
				}
				consecutiveCorrect = 0;      // reset correct streak
			}
		}
		else      // if answer was wrong
		{
			consecutiveWrong++;      // increase wrong streak
			consecutiveCorrect = 0;      // reset correct streak

			if (consecutiveWrong == 2)      // if two wrong answers in a row
			{
				lives--;      // remove one life
				consecutiveWrong = 0;      // reset wrong streak
				cout << "You've lost a life! Lives: " << lives << endl;

				if (lives <= 0)      // if no lives remain
				{
					cout << "No lives remaining! Quiz attempt ended.\n";
					break;      // stop quiz!
				}
			}
		}
	}

	cout << "\nResults:\n";
	for (i = 0; i < NUM_QUESTIONS; i++)
	{
		if (QUIZ_RESULTS[i][1] == 0) break;

		cout << "Q" << i + 1 << ". " << QUIZ_RESULTS[i][0] << ' ';
		if (QUIZ_RESULTS[i][1] == 1)
			cout << "+ ";
		else if (QUIZ_RESULTS[i][1] == 2)
			cout << "- ";
		else if (QUIZ_RESULTS[i][1] == 3)
			cout << "* ";
		else if (QUIZ_RESULTS[i][1] == 4)
			cout << "/ ";

		cout << QUIZ_RESULTS[i][2] << " = " << QUIZ_RESULTS[i][4] << " | Your answer: " << QUIZ_RESULTS[i][3] << " | " << (QUIZ_RESULTS[i][5] == 1 ? "Correct" : "Wrong") << '\n';
		totalCorrect += QUIZ_RESULTS[i][5];
	}

	cout << "\nYou got " << totalCorrect << "/20 correct.\n";

	if (totalCorrect >= 10 && totalCorrect <= 12)      // low range
		pointsEarned = 1;      // award 1 point
	else if (totalCorrect >= 13 && totalCorrect <= 17)      // medium range
		pointsEarned = 2;      // award 2 points
	else if (totalCorrect >= 18 && totalCorrect <= 20)      // high range
		pointsEarned = 3;      // award 3 points

	currentUser.userDojoPoints += pointsEarned;

	cout << "DojoPoints earnt this attempt: " << pointsEarned << endl;
	cout << "Total DojoPoints: " << currentUser.userDojoPoints << endl;

	writeAttemptToFile(totalCorrect, currentUser.userDojoPoints);      // save quiz attempt to text file
	updateFileRecord();      // write updated pupil details to users file
}

void Pupil::takeQuizMCQ()      // run MCQ
{
	short i, j;
	short operand1 = 0, rndArithOp = 0, operand2 = 0, actualAns = 0, userAns = 0;
	short opt[4];
	char pick;
	short correct;
	// initialise variables
	short lives = 3;
	short consecutiveWrong = 0;
	short consecutiveCorrect = 0;
	short totalCorrect = 0;
	short pointsEarned = 0;

	for (i = 0; i < NUM_QUESTIONS; i++)
		for (j = 0; j < 6; j++) QUIZ_RESULTS[i][j] = 0;

	srand((unsigned)time(0));
	cout << "(Enter 999 to quit)\n";

	for (i = 0; i < NUM_QUESTIONS; i++)
	{
		correct = 0;
		rndArithOp = rand() % 4 + 1;

		operand1 = rand() % currentUser.userMaxNum + 1;
		operand2 = rand() % 12 + 1;

		if (rndArithOp == 1)      // addition
		{
			actualAns = operand1 + operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " plus " << operand2 << "?\n";
		}
		else if (rndArithOp == 2)
		{
			while (operand1 < operand2)      // ensure subtraction is not negative
				operand1 = rand() % currentUser.userMaxNum + 1;      // regenerate first operand

			actualAns = operand1 - operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " take away " << operand2 << "?\n";
		}
		else if (rndArithOp == 3)      // multiplication
		{
			actualAns = operand1 * operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " times " << operand2 << "?\n";
		}
		else      // division
		{
			short divisor = rand() % 12 + 1;
			short quotient = rand() % currentUser.userMaxNum + 1;
			operand2 = divisor;
			operand1 = divisor * quotient;      // generate divisible first operand
			actualAns = operand1 / operand2;
			cout << "Q" << i + 1 << ". What is " << operand1 << " divided by " << operand2 << "?\n";
		}

		opt[0] = actualAns;
		opt[1] = actualAns + (rand() % 5 + 1);
		opt[2] = actualAns - (rand() % 5 + 1);
		opt[3] = actualAns + (rand() % 9 + 2);

		if (opt[2] < 0) opt[2] = 0;

		for (short a = 0; a < 4; a++)
		{
			for (short b = a + 1; b < 4; b++)
			{
				if (opt[a] == opt[b]) opt[b] = opt[b] + 1;
			}
		}

		for (short s = 0; s < 10; s++)      // shuffle answer order several times
		{
			short x = rand() % 4;      // choose first random index
			short y = rand() % 4;      // choose second random index
			short temp = opt[x];      // temporary storage for swap
			opt[x] = opt[y];      // swap value into first position
			opt[y] = temp;      // complete swap
		}

		cout << "a) " << opt[0] << "\n";
		cout << "b) " << opt[1] << "\n";
		cout << "c) " << opt[2] << "\n";
		cout << "d) " << opt[3] << "\n";

		pick = validationCheckMCQ();
		if (pick == '9') break;

		// convert options to numeric answers
		if (pick == 'a')
			userAns = opt[0];
		else if (pick == 'b')
			userAns = opt[1];
		else if (pick == 'c')
			userAns = opt[2];
		else
			userAns = opt[3];

		if (userAns == actualAns) correct = 1;

		QUIZ_RESULTS[i][0] = operand1;
		QUIZ_RESULTS[i][1] = rndArithOp;
		QUIZ_RESULTS[i][2] = operand2;
		QUIZ_RESULTS[i][3] = userAns;
		QUIZ_RESULTS[i][4] = actualAns;
		QUIZ_RESULTS[i][5] = correct;

		if (correct == 1)      // if answers was right
		{
			consecutiveCorrect++;
			consecutiveWrong = 0;

			if (consecutiveCorrect == 2)
			{
				if (lives < 3)      // only award extra life if below maximum
				{
					lives++;      // increase lives
					cout << "You've gained a life! Lives: " << lives << endl;
				}
				consecutiveCorrect = 0;      // reset correct streak
			}
		}
		else      // if answer was wrong
		{
			consecutiveWrong++;
			consecutiveCorrect = 0;

			if (consecutiveWrong == 2)      // if two wrong answers in a row
			{
				lives--;      // remove a life
				consecutiveWrong = 0;      // reset wrong streak
				cout << "You've lost a life! Lives: " << lives << endl;

				if (lives <= 0)      // if no lives remain
				{
					cout << "No lives remaining! Quiz attempt ended.\n";
					break;      // stop quiz!
				}
			}
		}
	}

	cout << "\nResults:\n";
	for (i = 0; i < NUM_QUESTIONS; i++)
	{
		if (QUIZ_RESULTS[i][1] == 0) break;

		cout << "Q" << i + 1 << ". " << QUIZ_RESULTS[i][0] << ' ';
		if (QUIZ_RESULTS[i][1] == 1)
			cout << "+ ";
		else if (QUIZ_RESULTS[i][1] == 2)
			cout << "- ";
		else if (QUIZ_RESULTS[i][1] == 3)
			cout << "* ";
		else if (QUIZ_RESULTS[i][1] == 4)
			cout << "/ ";

		cout << QUIZ_RESULTS[i][2] << " = " << QUIZ_RESULTS[i][4]
		     << " | Your answer: " << QUIZ_RESULTS[i][3] << " | "
		     << (QUIZ_RESULTS[i][5] == 1 ? "Correct" : "Wrong") << '\n';

		totalCorrect += QUIZ_RESULTS[i][5];
	}

	cout << "\nYou got " << totalCorrect << "/20 correct.\n";

	if (totalCorrect >= 10 && totalCorrect <= 12)      // low range
		pointsEarned = 1;      // award 1 point
	else if (totalCorrect >= 13 && totalCorrect <= 17)      // medium range
		pointsEarned = 2;      // award 2 points
	else if (totalCorrect >= 18 && totalCorrect <= 20)      // high range
		pointsEarned = 3;      // award 3 points

	currentUser.userDojoPoints += pointsEarned;

	cout << "DojoPoints earnt this attempt: " << pointsEarned << endl;
	cout << "Total DojoPoints: " << currentUser.userDojoPoints << endl;

	writeAttemptToFile(totalCorrect, currentUser.userDojoPoints);      // save quiz attempt to text file
	updateFileRecord();      // write updated pupil details to users file
}

void Pupil::writeAttemptToFile(short totalCorrect, short totalDojoPoints)      // write quiz attempt to separate text file
{
	short i;
	char the_date[MAX_TIMESTAMP];      // timestamp buffer
	char *filename;      // dynamically allocated filename
	char rndText[5];      // random number text buffer
	int sizeFName, arraySize;      // ints for lengths used for filename allocation
	int unique;      // random number added to filename
	ofstream fout;      // output file stream

	the_date[0] = '\0';      // initialise timestamp string
	time_t now = time(NULL);      // get current time

	if (now != -1)      // if current time was retrieved successfully
		strftime(the_date, MAX_TIMESTAMP, "%y%m%d%H%M%S", gmtime(&now));      // format timestamp

	sizeFName = (int)strlen(currentUser.userFirstName.c_str());      // get length of first name
	arraySize = sizeFName + 22;      // calculate total filename buffer size
	filename = new char[arraySize];      // allocate memory for generated filename

	if (filename == NULL)      // check allocation
	{
		cout << "Error assigning dynamic memory!\n";
		return;
	}

	filename[0] = '\0';      // initialise filename string

	unique = rand() % 999 + 1;      // generate random number between 1 and 999
	snprintf(rndText, sizeof(rndText), "%d", unique);      // convert random number to text

	// append parameters
	strcat(filename, currentUser.userFirstName.c_str());
	strcat(filename, "-");
	strcat(filename, the_date);
	strcat(filename, "-");
	strcat(filename, rndText);
	strcat(filename, ".txt");

	fout.open(filename, ios::out);
	if (fout.fail())
	{
		cout << "Cannot open file for writing!\n";
		delete[] filename;      // release filename memory
		return;
	}

	fout << "Take quiz attempt\n";
	fout << "Name: " << currentUser.userFirstName
	     << "\t\tDate and Time: " << the_date << "\n\n";

	for (i = 0; i < NUM_QUESTIONS; i++)
	{
		if (QUIZ_RESULTS[i][1] == 0) break;

		fout << "Q" << i + 1 << ". " << QUIZ_RESULTS[i][0] << ' ';

		if (QUIZ_RESULTS[i][1] == 1)
			fout << "+ ";
		else if (QUIZ_RESULTS[i][1] == 2)
			fout << "- ";
		else if (QUIZ_RESULTS[i][1] == 3)
			fout << "* ";
		else if (QUIZ_RESULTS[i][1] == 4)
			fout << "/ ";
		else
			fout << "? ";

		fout << QUIZ_RESULTS[i][2] << " = " << QUIZ_RESULTS[i][4]
		     << " | User answer: " << QUIZ_RESULTS[i][3] << " | "
		     << (QUIZ_RESULTS[i][5] == 1 ? "Correct" : "Wrong") << '\n';
	}

	fout << "\nScore: " << totalCorrect << "/20\n";
	fout << "Total DojoPoints after this attempt: " << totalDojoPoints << "\n";

	fout.close();      // close file
	delete[] filename;      // release filename memory
}

void Pupil::updateFileRecord()      // update this pupil's record in users file
{
	ifstream fin("users.txt", ios::in);      // open users file for reading
	vector<userDetails> allUsers;      // store all user records in memory
	userDetails temp;      // temporary structure for reading rows
	int i;

	if (fin.fail())
	{
		cout << "Error opening users file for reading!\n";
		return;
	}

	while (fin >> temp.userFirstName >> temp.userUserName >>
	       temp.userPassword >> temp.userLevel >> temp.userMaxNum >>
	       temp.userTableNum >> temp.userDojoPoints >> temp.userTeacher >>
	       temp.userClassRoom >> temp.userQuizType)      // read one complete row at a time
	{
		if (temp.userUserName == currentUser.userUserName)      // if this row belongs to logged-in pupil...
		{
			// update parameters
			temp.userFirstName = currentUser.userFirstName;
			temp.userPassword = currentUser.userPassword;
			temp.userLevel = currentUser.userLevel;
			temp.userMaxNum = currentUser.userMaxNum;
			temp.userTableNum = currentUser.userTableNum;
			temp.userDojoPoints = currentUser.userDojoPoints;
			temp.userTeacher = currentUser.userTeacher;
			temp.userClassRoom = currentUser.userClassRoom;
			temp.userQuizType = currentUser.userQuizType;
		}

		allUsers.push_back(temp);      // store record in vector
	}

	fin.close();

	ofstream fout("users.txt", ios::out);      // reopen original file for overwriting

	if (fout.fail())      // check whether output file opened correctly
	{
		cout << "Error opening users file for writing!\n";
		return;
	}

	for (i = 0; i < (int)allUsers.size(); i++)      // write all records back to the original file
	{
		fout << allUsers[i].userFirstName << ' ' << allUsers[i].userUserName << ' '
		     << allUsers[i].userPassword << ' ' << allUsers[i].userLevel << ' '
		     << allUsers[i].userMaxNum << ' ' << allUsers[i].userTableNum << ' '
		     << allUsers[i].userDojoPoints << ' ' << allUsers[i].userTeacher << ' '
		     << allUsers[i].userClassRoom << ' ' << allUsers[i].userQuizType;

		if (i < (int)allUsers.size() - 1)      // avoid extra blank line at end of file
		{
			fout << endl;
		}
	}

	fout.close();      // close updated users file
}