# Python Twelve Times Tables Project, Quiz Data | Hugo Standera | Last Modified: 21/12/2026
# Data handling: making questions, the QUIZ_RESULTS 2D list, and reading/writing quiz attempt files. Kept in its own file so the data code is separate from the GUI code

import os		# for quiz attempts folder and file paths
import glob		# for finding pupil's attempt files with a '*' wildcard
import re		# regular expressions, for finding grade in an attempt file
import random		# for random questions and the random number in the file name
from datetime import datetime		# for the date and time of each attempt

NUM_QUIZ_QUESTIONS = 20		# global setting for number of quiz questions (rows of the QUIZ_RESULTS list)
NUM_COLUMNS = 6		# columns of the QUIZ_RESULTS list
RESULTS_DIR = "quiz_attempts"		# folder holds every quiz attempt file, keeps the programme folder tidier

# column numbers of QUIZ_RESULTS (row[USER_ANSWER] was easier to read than row[3])
OPERAND1 = 0
OPERATOR = 1		# 1 = +, 2 = -, 3 = x, 4 = ÷
OPERAND2 = 2
USER_ANSWER = 3
CORRECT_ANSWER = 4
IS_CORRECT = 5		# 1 if correct, 0 if wrong

OPERATORS = {		# dictionary, operator number is the key, [symbol, name] is value
    1 : ["+", "Addition"],
    2 : ["-", "Subtraction"],
    3 : ["x", "Multiplication"],		# x instead of *, as it's what children would be used to
    4 : ["÷", "Division"]
}

#############
# QUESTIONS #
#############

def makeQuestion(arithOp, tableNum, step):		# f. for building one tables question
    # only the question and answer change between the four tables, shared by learn tables and the quiz
    if arithOp == 1:		# addition
        operand1 = tableNum
        operand2 = step
        answer = tableNum + step
    elif arithOp == 2:		# subtraction, answer can never go negative
        operand1 = tableNum + step
        operand2 = tableNum
        answer = step
    elif arithOp == 3:		# multiplication
        operand1 = tableNum
        operand2 = step
        answer = tableNum * step
    else:		# division, multiples of the number so the answer is always a whole number
        operand1 = tableNum * step
        operand2 = tableNum
        answer = step
    return operand1, operand2, answer		# python can return several values at once, unlike C++ or bash

def makeRandomQuestion():		# f. for a random quiz question
    arithOp = random.randint(1, 4)		# randint includes both ends, so 1 to 4
    tableNum = random.randint(1, 12)
    step = random.randint(1, 12)
    operand1, operand2, answer = makeQuestion(arithOp, tableNum, step)
    return arithOp, operand1, operand2, answer

################
# QUIZ RESULTS #
################

def createQuizResults():		# f. for creating the empty QUIZ_RESULTS 2D list
    quizResults = []
    for i in range(NUM_QUIZ_QUESTIONS):		# rows = questions
        row = []
        for j in range(NUM_COLUMNS):		# columns = details of each question
            row.append(0)
        quizResults.append(row)
    return quizResults

def calculateScore(quizResults, numAnswered):		# f. for adding up the correct column to get the score
    score = 0
    for i in range(numAnswered):		# only the answered rows, if the quiz ended early
        score += quizResults[i][IS_CORRECT]		# 1 adds a point, 0 adds nothing
    return score

def formatResultLine(row):		# f. for turning one row of QUIZ_RESULTS into readable text
    symbol = OPERATORS[row[OPERATOR]][0]		# column 1 stores the operator number, convert it into its symbol
    line = f"{row[OPERAND1]} {symbol} {row[OPERAND2]} = {row[USER_ANSWER]}"
    if row[IS_CORRECT] == 1:
        line += " (Correct)"
    else:
        line += f" (Incorrect, the answer was {row[CORRECT_ANSWER]})"
    return line

###########
# FILE IO #
###########

def writeResultsToFile(firstName, quizResults, numAnswered):		# f. for saving the attempt (as FIRSTNAME-YYYYMMDDHHMMSS-RND.txt)
    now = datetime.now()
    fileName = firstName.upper() + "-" + now.strftime("%Y%m%d%H%M%S") + "-" + str(random.randint(1, 999)) + ".txt"		# random 1-999 keeps two pupils with the same name apart
    score = calculateScore(quizResults, numAnswered)

    os.makedirs(RESULTS_DIR, exist_ok=True)		# create the folder the first time, exist_ok=True prevents error if it is already there
    with open(os.path.join(RESULTS_DIR, fileName), "w", encoding="utf-8") as file:		# puts the folder in front of the file name, "w" creates the file, with closes it automatically. utf-8 needed for the ÷ symbol
        file.write("Pupil: " + firstName + "\n")		# first lines: pupil name and date of the attempt
        file.write("Date/time: " + now.strftime("%d/%m/%Y %H:%M:%S") + "\n\n")
        for i in range(numAnswered):		# one line per question
            file.write(formatResultLine(quizResults[i]) + "\n")
        file.write("\nYou achieved a grade of " + str(score) + "/" + str(NUM_QUIZ_QUESTIONS) + ".\n")		# last line, found again by readScore

    return fileName

def listAttemptFiles(firstName):		# f. for finding this pupil's quiz attempt files
    filePaths = glob.glob(os.path.join(RESULTS_DIR, firstName.upper() + "-*.txt"))		# * matches any date and random number
    filePaths.sort(reverse=True)		# timestamp is in the file name, so reverse sorting puts the newest attempt first
    fileNames = []
    for filePath in filePaths:
        fileNames.append(os.path.basename(filePath))		# just the file name for the dropdown, without the folder in front
    return fileNames

def readAttemptFile(fileName):		# f. for reading a whole attempt file
    with open(os.path.join(RESULTS_DIR, fileName), "r", encoding="utf-8") as file:		# raises an OSError if the file is missing, caught in the GUI
        return file.read()

def readScore(contents):		# f. for finding the grade line with a regular expression
    # r"..." = raw string, \s* = any number of spaces, (\d+) = captures one or more digits, / = the slash in 17/20
    match = re.search(r"grade of\s*(\d+)\s*/\s*(\d+)", contents, re.IGNORECASE)		# not case sensitive
    if match:
        return int(match.group(1)), int(match.group(2))		# group(1) = score, group(2) = total
    return -1, -1

def attemptDate(fileName):		# f. for turning the timestamp in a file name into a chart label
    timestamp = fileName.split("-")[1]
    return timestamp[6:8] + "/" + timestamp[4:6] + " " + timestamp[8:10] + ":" + timestamp[10:12]		# slices out day, month, hour and minute