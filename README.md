# OOP Maths Learning C++ Project

A console-based maths learning and quiz application written in C++ for primary school teachers and pupils.

The programme uses object-oriented programming and separate compilation, with dedicated `System`, `Teacher`, and `Pupil` classes. It includes user login, maths practice, quizzes, user management, quiz statistics, and file-based data storage.

## Features

### Pupil Features

- User login system using a text file (`users.txt`).
- Practice addition, subtraction, multiplication, and division tables.
- Take randomly generated maths quizzes.
- Supports both standard answer-entry and multiple-choice quizzes.
- Three-life quiz system, with lives gained or lost based on consecutive answers.
- Earn Dojo Points based on quiz performance.
- Quiz attempts are saved to text files for later review.

### Teacher Features

- Add, edit, and remove users.
- View pupil quiz attempts.
- View individual pupil statistics.
- View overall class statistics.
- View pupil Dojo Points and quiz performance.

## Object-Oriented Programming

The project demonstrates several C++ OOP concepts, including:

- Classes and objects.
- Inheritance.
- Constructors and destructors.
- Copy constructors.
- Dynamic memory allocation.
- Operator overloading.
- Friend functions.
- Vectors.
- Structures.
- Exception handling.
- File input/output.
- Separate compilation using header and implementation files.

## Project Files

- `Main.cpp` — main programme and menu control.
- `System.cpp` / `System.h` — login, validation, menus, and shared user functionality.
- `Pupil.cpp` / `Pupil.h` — pupil learning and quiz functionality.
- `Teacher.cpp` / `Teacher.h` — teacher user-management and statistics functionality.
- `users.txt` — stores user login details, settings, and statistics.

**The programme will not function correctly without the `users.txt` file present in the same directory as the programme files.**

## How to Compile

Make sure you have a C++ compiler installed, such as g++ or Dev-C++.

Open a terminal in the project folder and run:

```bash
g++ Main.cpp Pupil.cpp System.cpp Teacher.cpp -o OOPProject
