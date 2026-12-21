# Python Times Tables Project

A desktop maths learning and quiz application for primary school pupils, written in Python with a Tkinter GUI.

The programme is split into three files: the GUI (`twelve_times_tables.py`), the data handling (`quizData.py`) and the maths facts API (`mathsApi.py`), so the interface code is kept separate from the data and network code.

## Features

- Login screen, checked against `users.txt` using MD5-hashed passwords.
- Learn the addition, subtraction, multiplication and division tables from 1 to 20, with "higher/lower" hints until each answer is correct.
- Randomly generated 20-question quiz using all four operators.
- Three-life quiz system: two correct answers in a row gain a life, and two wrong answers in a row lose one.
- Type `999` or press **Quit quiz** to stop a quiz early.
- Quiz attempts are saved to timestamped text files in `quiz_attempts/`.
- Stats screen to reopen any past attempt from a dropdown.
- Matplotlib bar chart of the pupil's score progress, embedded in a Tkinter window.
- "Did you know?" maths facts about the table number or quiz score, from the Wolfram Alpha API.

## Python Concepts

- Classes, a constructor and instance variables (`TablesApp`).
- Tkinter frames, widgets, event binding and pop-up windows.
- Lists, 2D lists and dictionaries.
- Functions returning several values at once.
- Exception handling for bad input, missing files and network errors.
- File input/output, `glob` wildcards and `os.path`.
- Regular expressions to read scores back from saved files.
- HTTP requests and JSON parsing with `requests`.
- Charts with `matplotlib`.

## Project Files

- `twelve_times_tables.py`: the GUI and the main programme.
- `quizData.py`: question generation, the quiz results 2D list, and saving and reading attempt files.
- `mathsApi.py`: Wolfram Alpha API requests.
- `users.txt`: user login details.
- `requirements.txt`: Python packages needed.
- `quiz_attempts/`: created automatically after the first quiz.

## Users File Format

Each line of `users.txt` holds one user, with columns separated by spaces:

```
FirstName Username MD5PasswordHash
```

## Demo Accounts

| Username | Password |
|----------|----------|
| `ebrown` | `2345`   |
| `lwalsh` | `3456`   |
| `akelly` | `4567`   |

## How to Run

Requires Python 3 with Tkinter (included with the standard Windows and macOS installers).

```bash
pip install -r requirements.txt
python twelve_times_tables.py
```

Run it from inside this folder, so it can find `users.txt`.

### Maths facts (optional)

The maths facts need a free Wolfram Alpha App ID from the [Wolfram Alpha developer portal](https://developer.wolframalpha.com/). Set it as an environment variable before running:

```bash
export WOLFRAM_APP_ID=your-app-id        # Linux / macOS
set WOLFRAM_APP_ID=your-app-id           # Windows Command Prompt
```

Without it, the programme still works and shows "Unable to load a maths fact right now." in place of a fact.
