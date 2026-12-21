// libraries included
#include <cstdlib>
#include <fstream>
#include <iostream>

// header files included
#include "Pupil.h"
#include "System.h"
#include "Teacher.h"

using namespace std;      // use standard namespace

void exitProgramme()      // helper function to end the programme
{
	cout << "Exit Programme\n";
	exit(0);
}

int main()      // main programme function
{
	System appUser;      // System object handles login and menus
	Teacher muinteoir(35);      // Teacher object to manage teacher features
	Pupil daltaBunscoile;      // Pupil object to manage pupil features
	ifstream fin;
	short choice;
	short manageChoice;      // storage for submenu choice
	short row;      // storage for selected record number
	short i;

	while (!appUser.login(fin))      // repeat this loop until the login succeeds!
	{
	}

	// TEACHER
	if (appUser.getLevel() == 1)
	{
		muinteoir.setCurrentUser(&appUser);      // copy logged-in user into a teacher object
		muinteoir.loadUsersFromFile();      // populate vector from the users file

		for (;;)      // infinite loop (until an explicit break or exit occurss)
		{
			choice = appUser.teacherMenu();      // display teacher menu and store choice

			switch (choice)
			{
				case 1:      // manage users option
					manageChoice = appUser.manageUsersMenu();

					switch (manageChoice)      // submenu
					{
						case 1:      // edit user option
							if (muinteoir.getRows() == 0)      // check that there areany users to edit
							{
								cout << "No users found\n";
								break;
							}

							cout << "Please select user to edit:\n";
							for (i = 0; i < muinteoir.getRows(); i++)      // loop through all stored users
							{
								cout << i + 1 << ". "
								     << muinteoir.getFirstName(i) << " ("      // display the user's first name
								     << muinteoir.getUserName(i) << ")\n";      // display their username
							}

							row = appUser.validateNumEntry(1, muinteoir.getRows());      // validate the selected row
							muinteoir.editUser(row - 1);      // convert displayed row number to a vector index
							muinteoir.writeUsersToFile();      // save any changes to the file
							break;

						case 2:      // add user option
							muinteoir.addUser();
							muinteoir.writeUsersToFile();
							break;

						case 3:      // remove user option
							if (muinteoir.getRows() == 0)      // check that there are users to remove
							{
								cout << "No users found\n";
								break;
							}

							cout << "Please select user to remove:\n";
							for (i = 0; i < muinteoir.getRows(); i++)      // loop through all stored users
							{
								cout << i + 1 << ". "      // display number starting from 1
								     << muinteoir.getFirstName(i) << " ("      // display the user's first name
								     << muinteoir.getUserName(i) << ")\n";      // display their username
							}

							row = appUser.validateNumEntry(1, muinteoir.getRows());      // validate the selected row
							muinteoir.removeUser(row - 1);      // convert displayed row number to a vector index
							muinteoir.writeUsersToFile();      // save updated records to file
							break;

						default:      // default case for any unexpected submenu values
							cout << "Invalid manage users choice!\n";
							break;
					}
					break;      // exit teacher users menu

				case 2:      // view student quiz attempts option
					muinteoir.viewStudentQuizAttempts();      // display attempt files and selected attempt contents
					break;

				case 3:      // view class statistics option
					muinteoir.viewClassStatistics();      // display class dojo point stats
					break;

				case 4:      // view student statistics option
					muinteoir.viewStudentStatistics();      // display stats for the selected pupil
					break;

				case 5:      // teacher exit option
					muinteoir.writeUsersToFile();      // save any changes before exiting!
					exitProgramme();      // terminate the programme
					break;

				default:      // for any unexpected menu value
					cout << "Invalid menu choice!\n";
					break;
			}
		}
	}

	// PUPIL
	else if (appUser.getLevel() == 2)
	{
		daltaBunscoile.setCurrentUser(&appUser);      // copy logged-in user into pupil object

		for (;;)      // infinite loop
		{
			choice = appUser.pupilMenu();      // display pupil menu and store user choice

			switch (choice)      // switch on choice
			{
				case 1:      // learn tables option
					cout << "Learn tables\n";
					daltaBunscoile.chooseTableNum();
					daltaBunscoile.chooseArithOp();
					daltaBunscoile.learnTables();
					break;

				case 2:      // take quiz option
					cout << "Take quiz\n";
					if (appUser.getQuizType() == 2)      // if pupil is assigned MCQ quiz type...
						daltaBunscoile.takeQuizMCQ();      // ...run MCQ
					else      // ...otherwise use the regular quiz
						daltaBunscoile.takeQuiz();
					break;

				case 3:      // pupil quit option
					exitProgramme();      // terminate the programme
					break;

				default:      // for any unexpected menu value
					cout << "Invalid menu choice!\n";
					break;
			}
		}
	}
	else      // if the file accidentaly stored an invalid user level
	{
		cout << "Invalid user level!\n";
	}

	return 0;      // programme ended successfully!
}