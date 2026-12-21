# Times Tables Learning System, in Four Versions

One project, rebuilt each semester in a new language or paradigm as part of my BEng (Hons) Automation Engineering programming modules at South East Technological University (SETU).

Each version is a maths learning and quiz application for primary school pupils: users log in, practise the times tables, take a quiz and have their results saved. Because the problem stays the same, the differences between the versions show what each language and approach brings.

## The Versions

| # | Folder | Language | Interface | Structure | Main things learnt |
|---|--------|----------|-----------|-----------|--------------------|
| 1 | [`01-cpp-procedural`](01-cpp-procedural) | C++ | Console | Single file, functions | File I/O, dynamic 2D arrays, login from a text file |
| 2 | [`02-cpp-oop`](02-cpp-oop) | C++ | Console | `System`, `Teacher` and `Pupil` classes across header and source files | Inheritance, constructors and destructors, operator overloading, exceptions, separate compilation |
| 3 | [`03-bash`](03-bash) | Bash | Terminal | Single script, functions | MD5 password hashing, associative arrays, regex validation, Linux text tools |
| 4 | [`04-python`](04-python) | Python | Tkinter GUI | GUI, data and API code in separate files | GUI events, an external REST API, matplotlib charts |

## How It Grew

- **Version 1** set the core: teacher and pupil logins from a text file, times tables practice, and a quiz with lives and attempts saved to text files.
- **Version 2** rebuilt the same programme with object-oriented design, splitting it into `System`, `Teacher` and `Pupil` classes, and added multiple-choice quizzes.
- **Version 3** moved it to Linux as a Bash script and replaced plain-text passwords with MD5 hashes.
- **Version 4** gave it a graphical interface for the first time, with a score progress chart and maths facts pulled from the Wolfram Alpha API.

## Running a Version

Each folder has its own README with build or run instructions, file formats and demo accounts.

Versions 1 and 2 keep passwords as plain text in `users.txt`, as I wrote them at the time; version 3 was where I switched to MD5 hashes. All accounts in these files are demo data only.

Version 1 was written in Dev-C++ on Windows and uses the Windows-only `itoa` function, so it compiles on Windows but not with g++ on Linux. Versions 2 to 4 run on Windows, Linux and macOS.

## History

Each version started as its own repository. They were merged here with `git subtree`, so the original commit history of every version is kept.
