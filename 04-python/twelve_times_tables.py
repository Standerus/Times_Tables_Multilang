# Python Tkinter Twelve Times Tables Project | Hugo Standera | Last Modified: 21/12/2026

# USERNAMES		PASSWORDS
# ebrown		2345
# lwalsh		3456
# akelly		4567

import tkinter as tk		# GUI library
from tkinter import messagebox		# for pop-up message boxes
from tkinter import ttk		# themed widgets, for Combobox dropdown
import random		# for picking a random praise message in tables learning and quiz
import hashlib		# for the MD5 hash of the password
import matplotlib.pyplot as plt		# for the bar chart
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg		# for putting a matplotlib chart inside a tkinter window

import quizData		# file for questions, QUIZ_RESULTS and the attempt files
import mathsApi		# file for connecting to Wolfram Alpha for maths facts

# look of the programme
TEAL = "#00695C"		# for titles, questions and main buttons
CORAL = "#E64A19"		# for wrong answers, lives and quit buttons
GREEN = "#2E7D32"		# for correct answer, praises and the score
YELLOW = "#FFC107"		# for some maths fact and chart buttons
PURPLE = "#6A1B9A"		# for maths facts
LIGHT_GREY = "gainsboro"		# for return to menu buttons
BLACK = "black"
WHITE = "white"
CREAM = "#FFF8E7"
BG_COLOUR = CREAM		# background of every screen, softer on the eyes than white
TITLE_FONT = ("Arial", 26, "bold")
TEXT_FONT = ("Arial", 18)
BUTTON_FONT = ("Arial", 16)
SMALL_FONT = ("Arial", 13)

NUM_LEARN_QUESTIONS = 12		# twelve times tables
MAX_TABLE_NUM = 20		# pupil can learn tables from 1 to 20
MAX_LIVES = 3		# lives at the start of a quiz
QUIT_CODE = 999		# an alternative way to quit the quiz

PRAISE = ["Well done", "That's brilliant", "Super job", "Fantastic"]		# one is picked at random for every correct answer, to make the praise seem less robotic

USERS_FILE = "users.txt"		# relative path (programme must be run from the same folder)
# column numbers of each line in the users file, separated by spaces
FIRST_NAME = 0
USER_NAME = 1
PASSWORD = 2		# MD5 hash, real password never stored

OPERATOR_COLOURS = {1 : TEAL, 2 : CORAL, 3 : GREEN, 4 : PURPLE}		# button colours for each operator number

##############
# USERS FILE #
##############

def hashPassword(password):		# f. for encrypting the password with MD5 method (hash returned)
    return hashlib.md5(password.encode()).hexdigest()   # encode() turns the text into bytes, hexdigest() gives a 32 character hash, same as md5sum in my bash script

def checkLogin(userName, password):		# f. for finding the user in the users file (list of their details returned, or an empty list if not found)
    md5Pwd = hashPassword(password)		# hash what was typed, then compare it to the hash in the file
    with open(USERS_FILE, "r", encoding="utf-8") as file:		# raises an OSError if the file is missing, caught in login()
        for line in file:		# loop through file line by line
            details = line.split()		# split on spaces into a list
            if len(details) > PASSWORD and details[USER_NAME] == userName and details[PASSWORD] == md5Pwd:		# 'len' check skips blank lines
                return details
    return []		# no match

class TablesApp:
    def __init__(self, window):		# constructor, runs once when the app is created
        self.window = window

        # instance variables, instead of globals
        self.firstName = ""
        self.arithOp = 0		# arith. operators (1 = +, 2 = -, 3 = x, 4 = ÷)
        self.tableNum = 0		# the table number chosen by the pupil
        self.questionNum = 0		# which question the pupil is currently on
        self.actualAnswer = 0		# the correct answer of the current learn tables question

        # quiz var.s
        self.QUIZ_RESULTS = quizData.createQuizResults()		# 20 x 6 2D list
        self.lives = MAX_LIVES
        self.correctInARow = 0
        self.wrongInARow = 0

        # create frames, one per screen
        self.frameLogin = tk.Frame(window, bg=BG_COLOUR)
        self.frameMenu = tk.Frame(window, bg=BG_COLOUR)
        self.frameChoose = tk.Frame(window, bg=BG_COLOUR)
        self.frameLearn = tk.Frame(window, bg=BG_COLOUR)
        self.frameQuiz = tk.Frame(window, bg=BG_COLOUR)
        self.frameResults = tk.Frame(window, bg=BG_COLOUR)
        self.frameStats = tk.Frame(window, bg=BG_COLOUR)
        self.allFrames = [self.frameLogin, self.frameMenu, self.frameChoose, self.frameLearn, self.frameQuiz, self.frameResults, self.frameStats]		# list, so showFrame can loop through them

        # build screens, as f. calls
        self.buildLoginScreen()
        self.buildMenuScreen()
        self.buildChooseScreen()
        self.buildLearnScreen()
        self.buildQuizScreen()
        self.buildResultsScreen()
        self.buildStatsScreen()

        # start screen
        self.showFrame(self.frameLogin)
        self.userEntry.focus()		# cursor initialised in the username box, so the user can type straight away

    def showFrame(self, frame):		# f. for hiding every screen, then showing the one passed in
        for f in self.allFrames:
            f.pack_forget()		# hide, but the widgets are kept for next time
        frame.pack(fill="both", expand=True)		# fill the whole window

    #########
    # LOGIN #
    #########

    def buildLoginScreen(self):
        welcomeLabel = tk.Label(self.frameLogin, text="Welcome to the tables learning system!", font=TITLE_FONT, fg=TEAL, bg=BG_COLOUR)
        welcomeLabel.pack(pady=40)

        userLabel = tk.Label(self.frameLogin, text="Username:", font=TEXT_FONT, bg=BG_COLOUR)
        userLabel.pack(pady=5)

        self.userEntry = tk.Entry(self.frameLogin, font=TEXT_FONT, width=20)
        self.userEntry.pack(pady=5)
        self.userEntry.bind("<Return>", self.login)		# Enter key does the same as button

        passwordLabel = tk.Label(self.frameLogin, text="Password:", font=TEXT_FONT, bg=BG_COLOUR)
        passwordLabel.pack(pady=5)

        self.passwordEntry = tk.Entry(self.frameLogin, font=TEXT_FONT, width=20, show="*")		# show="*" hides the password as it is typed
        self.passwordEntry.pack(pady=5)
        self.passwordEntry.bind("<Return>", self.login)

        loginButton = tk.Button(self.frameLogin, text="Login", font=BUTTON_FONT, width=15, bg=TEAL, fg=WHITE, command=self.login)
        loginButton.pack(pady=20)

    def login(self, event=None):		# f. for checking the username and password against the users file
        userName = self.userEntry.get().strip()		# strip() removes spaces at the start and end
        password = self.passwordEntry.get()
        try:
            userDetails = checkLogin(userName, password)
        except OSError:		# users file is missing
            messagebox.showerror("Error", "Error opening users file " + USERS_FILE)
            return

        if len(userDetails) == 0:		# empty list = no match
            messagebox.showerror("Login failed", "Incorrect username or password")
            self.passwordEntry.delete(0, tk.END)		# clear the password box for another try
            self.passwordEntry.focus()
            return		# leave function early

        self.firstName = userDetails[FIRST_NAME]		# pupil's name comes from the users file
        self.displayMenu()

    #############
    # MAIN MENU #
    #############

    def buildMenuScreen(self):
        self.menuTitleLabel = tk.Label(self.frameMenu, text="", font=TITLE_FONT, fg=TEAL, bg=BG_COLOUR)		# text set later in displayMenu, once the name is known
        self.menuTitleLabel.pack(pady=40)

        instructionsLabel = tk.Label(self.frameMenu, text="Please choose from below", font=TEXT_FONT, bg=BG_COLOUR)
        instructionsLabel.pack(pady=10)

        learnButton = tk.Button(self.frameMenu, text="Learn your 12 times tables", font=BUTTON_FONT, width=25, bg=TEAL, fg=WHITE, command=self.displayChooseScreen)
        learnButton.pack(pady=15)

        quizButton = tk.Button(self.frameMenu, text="Take the tables quiz", font=BUTTON_FONT, width=25, bg=TEAL, fg=WHITE, command=self.startQuiz)
        quizButton.pack(pady=15)

        statsButton = tk.Button(self.frameMenu, text="View your stats", font=BUTTON_FONT, width=25, bg=TEAL, fg=WHITE, command=self.displayStats)
        statsButton.pack(pady=15)

        quitButton = tk.Button(self.frameMenu, text="Quit", font=BUTTON_FONT, width=25, bg=CORAL, fg=WHITE, command=self.quitProgram)
        quitButton.pack(pady=15)

    def displayMenu(self):
        self.menuTitleLabel.config(text="Hi " + self.firstName + ", what would you like to do today?")		# config() changes a widget after it's made
        self.showFrame(self.frameMenu)

    ####################################
    # CHOOSE TABLE NUMBER AND OPERATOR #
    ####################################

    def buildChooseScreen(self):
        titleLabel = tk.Label(self.frameChoose, text="Choose your table!", font=TITLE_FONT, fg=TEAL, bg=BG_COLOUR)
        titleLabel.pack(pady=30)

        numberLabel = tk.Label(self.frameChoose, text="Type a number between 1 and " + str(MAX_TABLE_NUM) + ":", font=TEXT_FONT, bg=BG_COLOUR)
        numberLabel.pack(pady=10)

        self.tableEntry = tk.Entry(self.frameChoose, font=TEXT_FONT, width=5, justify="center")
        self.tableEntry.pack(pady=10)

        operatorLabel = tk.Label(self.frameChoose, text="Then press a button to pick +, -, x or ÷", font=TEXT_FONT, bg=BG_COLOUR)
        operatorLabel.pack(pady=10)

        # one button per operator, all inside a small frame so they'll sit side by side
        buttonFrame = tk.Frame(self.frameChoose, bg=BG_COLOUR)
        buttonFrame.pack(pady=10)
        for arithOp in quizData.OPERATORS:		# loops through keys 1 to 4
            symbol = quizData.OPERATORS[arithOp][0]
            name = quizData.OPERATORS[arithOp][1]
            # op=arithOp stores the operator when the button is made, otherwise all 4 buttons would use the division one
            opButton = tk.Button(buttonFrame, text=symbol + "  " + name, font=BUTTON_FONT, width=14, bg=OPERATOR_COLOURS[arithOp], fg=WHITE, command=lambda op=arithOp: self.startLearning(op))
            opButton.pack(side="left", padx=8)		# side="left" puts the buttons in a row

        menuButton = tk.Button(self.frameChoose, text="Return to menu", font=BUTTON_FONT, width=15, bg=LIGHT_GREY, fg=BLACK, command=self.displayMenu)
        menuButton.pack(pady=40)

    def displayChooseScreen(self):
        self.tableEntry.delete(0, tk.END)		# clear the last table number
        self.showFrame(self.frameChoose)
        self.tableEntry.focus()

    def startLearning(self, arithOp):		# f. for checking the table number, then starting the learn tables screen
        try:
            tableNum = int(self.tableEntry.get())		# int() raises a ValueError for letters or an empty box
            if tableNum < 1 or tableNum > MAX_TABLE_NUM:
                raise ValueError		# out of range, handled the same as a bad number
        except ValueError:
            messagebox.showerror("Oops!", "Please type a whole number between 1 and " + str(MAX_TABLE_NUM) + ".")
            self.tableEntry.delete(0, tk.END)
            return

        self.arithOp = arithOp
        self.tableNum = tableNum
        self.questionNum = 1		# tables to start at row 1
        operatorName = quizData.OPERATORS[arithOp][1]
        self.learnTitleLabel.config(text=self.firstName + ", let's learn the " + str(tableNum) + " times " + operatorName + " table!")
        self.factLabel.config(text="")		# clear the fact from last time
        self.showFrame(self.frameLearn)
        self.displayLearnQuestion()

    ################
    # LEARN TABLES #
    ################

    def buildLearnScreen(self):
        self.learnTitleLabel = tk.Label(self.frameLearn, text="", font=("Arial", 22, "bold"), fg=TEAL, bg=BG_COLOUR)
        self.learnTitleLabel.pack(pady=20)

        self.learnQuestionLabel = tk.Label(self.frameLearn, text="", font=("Arial", 30, "bold"), fg=TEAL, bg=BG_COLOUR)
        self.learnQuestionLabel.pack(pady=15)

        self.learnEntry = tk.Entry(self.frameLearn, font=TEXT_FONT, width=8, justify="center")
        self.learnEntry.pack(pady=5)
        self.learnEntry.bind("<Return>", self.checkLearnAnswer)

        submitButton = tk.Button(self.frameLearn, text="Submit answer", font=BUTTON_FONT, width=15, bg=TEAL, fg=WHITE, command=self.checkLearnAnswer)
        submitButton.pack(pady=10)

        self.hintLabel = tk.Label(self.frameLearn, text="", font=TEXT_FONT, bg=BG_COLOUR)		# praise, or higher/lower hint
        self.hintLabel.pack(pady=5)

        factButton = tk.Button(self.frameLearn, text="Show a maths fact", font=BUTTON_FONT, width=15, bg=YELLOW, fg=BLACK, command=self.showLearnFact)
        factButton.pack(pady=5)

        self.factLabel = tk.Label(self.frameLearn, text="", font=SMALL_FONT, wraplength=800, fg=PURPLE, bg=BG_COLOUR)		# wraplength so long facts go onto a new line and can be seen
        self.factLabel.pack(pady=5)

        menuButton = tk.Button(self.frameLearn, text="Return to menu", font=BUTTON_FONT, width=15, bg=LIGHT_GREY, fg=BLACK, command=self.displayMenu)
        menuButton.pack(pady=10)

    def displayLearnQuestion(self):
        operand1, operand2, self.actualAnswer = quizData.makeQuestion(self.arithOp, self.tableNum, self.questionNum)
        symbol = quizData.OPERATORS[self.arithOp][0]
        self.learnQuestionLabel.config(text="Q" + str(self.questionNum) + ".   " + str(operand1) + " " + symbol + " " + str(operand2) + " = ?")
        self.learnEntry.delete(0, tk.END)
        self.learnEntry.focus()

    def checkLearnAnswer(self, event=None):		# learning mode, pupil keeps trying until correct
        try:
            userAnswer = int(self.learnEntry.get())
        except ValueError:		# not a number
            self.hintLabel.config(text="Please type a number.", fg=CORAL)
            self.learnEntry.delete(0, tk.END)
            return

        if userAnswer == self.actualAnswer:
            self.hintLabel.config(text=random.choice(PRAISE) + " " + self.firstName + "! " + str(userAnswer) + " is correct!", fg=GREEN)
            self.questionNum += 1		# move on to next question
            if self.questionNum > NUM_LEARN_QUESTIONS:		# all 12 done
                self.endLearning()
            else:
                self.displayLearnQuestion()
        else:
            self.window.bell()		# little sound feedback for a wrong answer
            if userAnswer < self.actualAnswer:
                self.hintLabel.config(text="Not quite! Try a higher number.", fg=CORAL)
            else:
                self.hintLabel.config(text="Not quite! Try a lower number.", fg=CORAL)
            self.learnEntry.delete(0, tk.END)

    def endLearning(self):
        operatorName = quizData.OPERATORS[self.arithOp][1]
        messagebox.showinfo("Finished!", "Great job " + self.firstName + "! You completed the " + str(self.tableNum) + " times " + operatorName + " table!")
        self.hintLabel.config(text="")		# clear the last message, so it's not there the next time
        self.displayMenu()

    def showLearnFact(self):		# f. for getting a fact about the table number being learnt
        self.factLabel.config(text="Loading a maths fact...")
        self.window.update()		# redraw now, so the loading message shows while waiting for the API
        self.factLabel.config(text=mathsApi.getMathsFact(self.tableNum))

    ########
    # QUIZ #
    ########

    def buildQuizScreen(self):
        titleLabel = tk.Label(self.frameQuiz, text="Twelve times quiz", font=TITLE_FONT, fg=TEAL, bg=BG_COLOUR)
        titleLabel.pack(pady=15)

        self.livesLabel = tk.Label(self.frameQuiz, text="", font=TEXT_FONT, fg=CORAL, bg=BG_COLOUR)
        self.livesLabel.pack(pady=5)

        self.quizQuestionLabel = tk.Label(self.frameQuiz, text="", font=("Arial", 30, "bold"), fg=TEAL, bg=BG_COLOUR)
        self.quizQuestionLabel.pack(pady=15)

        self.quizEntry = tk.Entry(self.frameQuiz, font=TEXT_FONT, width=8, justify="center")
        self.quizEntry.pack(pady=5)
        self.quizEntry.bind("<Return>", self.checkQuizAnswer)

        submitButton = tk.Button(self.frameQuiz, text="Submit answer", font=BUTTON_FONT, width=15, bg=TEAL, fg=WHITE, command=self.checkQuizAnswer)
        submitButton.pack(pady=10)

        self.feedbackLabel = tk.Label(self.frameQuiz, text="", font=TEXT_FONT, bg=BG_COLOUR)
        self.feedbackLabel.pack(pady=5)

        quitInfoLabel = tk.Label(self.frameQuiz, text="Type " + str(QUIT_CODE) + " or press quit quiz to stop at any time", font=SMALL_FONT, bg=BG_COLOUR)
        quitInfoLabel.pack(pady=5)

        quitQuizButton = tk.Button(self.frameQuiz, text="Quit quiz", font=BUTTON_FONT, width=15, bg=CORAL, fg=WHITE, command=self.endQuiz)
        quitQuizButton.pack(pady=10)

    def startQuiz(self):		# f. for resetting everything for a new attempt
        self.QUIZ_RESULTS = quizData.createQuizResults()		# clear the results list before each attempt
        self.questionNum = 0		# this is also the number of questions answered so far
        self.lives = MAX_LIVES
        self.correctInARow = 0
        self.wrongInARow = 0
        self.feedbackLabel.config(text="Good luck " + self.firstName + "!", fg=TEAL)
        self.showFrame(self.frameQuiz)
        self.displayQuizQuestion()

    def displayQuizQuestion(self):
        arithOp, operand1, operand2, answer = quizData.makeRandomQuestion()

        # save the question into the 2D list now, the answer columns are filled in when pupil answers
        row = self.QUIZ_RESULTS[self.questionNum]		# row same list as in QUIZ_RESULTS, not a copy
        row[quizData.OPERAND1] = operand1
        row[quizData.OPERATOR] = arithOp
        row[quizData.OPERAND2] = operand2
        row[quizData.CORRECT_ANSWER] = answer

        symbol = quizData.OPERATORS[arithOp][0]
        self.quizQuestionLabel.config(text="Q" + str(self.questionNum + 1) + " of " + str(quizData.NUM_QUIZ_QUESTIONS) + ":   " + str(operand1) + " " + symbol + " " + str(operand2) + " = ?")		# +1 because questions are numbered from 1, rows from 0
        self.livesLabel.config(text="Lives: " + "♥ " * self.lives)		# string '*' number repeats the string, one heart per life
        self.quizEntry.delete(0, tk.END)
        self.quizEntry.focus()

    def checkQuizAnswer(self, event=None):
        try:
            userAnswer = int(self.quizEntry.get())
            if userAnswer < 0 or userAnswer > QUIT_CODE:		# only 0 to 999 accepted
                raise ValueError
        except ValueError:
            self.feedbackLabel.config(text="Please type a number between 0 and " + str(QUIT_CODE) + ".", fg=CORAL)
            self.quizEntry.delete(0, tk.END)
            return

        if userAnswer == QUIT_CODE:		# 999 ends the quiz early, not stored as an answer
            self.endQuiz()
            return

        row = self.QUIZ_RESULTS[self.questionNum]
        row[quizData.USER_ANSWER] = userAnswer

        if userAnswer == row[quizData.CORRECT_ANSWER]:
            row[quizData.IS_CORRECT] = 1
            self.feedbackLabel.config(text=random.choice(PRAISE) + "! That's correct!", fg=GREEN)
            self.correctInARow += 1
            self.wrongInARow = 0		# reset wrong streak
            if self.correctInARow == 2:		# if two correct answers in a row
                self.correctInARow = 0		# reset correct streak
                if self.lives < MAX_LIVES:		# only award extra life if below maximum
                    self.lives += 1
                    messagebox.showinfo("Extra Life!", "Two in a row! You won back a life. You now have " + str(self.lives) + " lives.")
        else:
            row[quizData.IS_CORRECT] = 0
            self.window.bell()
            self.feedbackLabel.config(text="Not quite! The answer was " + str(row[quizData.CORRECT_ANSWER]) + ".", fg=CORAL)
            self.wrongInARow += 1
            self.correctInARow = 0		# reset correct streak
            if self.wrongInARow == 2:		# if two wrong answers in a row
                self.wrongInARow = 0
                self.lives -= 1
                messagebox.showwarning("Life lost", "Two wrong in a row, you lost a life. You have " + str(self.lives) + " lives left.")

        self.questionNum += 1		# move on to the next question

        if self.lives == 0:		# no lives left, quiz is over
            messagebox.showinfo("Out of Lives", "Oh no, you're out of lives! Let's see how you did.")
            self.endQuiz()
        elif self.questionNum == quizData.NUM_QUIZ_QUESTIONS:		# last question answered
            self.endQuiz()
        else:
            self.displayQuizQuestion()

    def endQuiz(self):		# f. called at the end of the quiz, or when the pupil quits early
        if self.questionNum == 0:		# no questions answered, so no attempt to save
            messagebox.showinfo("Quiz stopped", "You didn't answer any questions, so nothing was saved.")
            self.displayMenu()
            return
        fileName = quizData.writeResultsToFile(self.firstName, self.QUIZ_RESULTS, self.questionNum)		# save quiz attempt to text file
        self.displayResults(fileName)

    ###########
    # RESULTS #
    ###########

    def buildResultsScreen(self):
        self.resultsTitleLabel = tk.Label(self.frameResults, text="", font=TITLE_FONT, fg=TEAL, bg=BG_COLOUR)
        self.resultsTitleLabel.pack(pady=10)

        self.scoreLabel = tk.Label(self.frameResults, text="", font=TEXT_FONT, fg=GREEN, bg=BG_COLOUR)
        self.scoreLabel.pack(pady=5)

        self.resultsText = tk.Text(self.frameResults, font=SMALL_FONT, width=50, height=16)		# text box to list every question and answer
        self.resultsText.pack(pady=5)

        self.savedLabel = tk.Label(self.frameResults, text="", font=("Arial", 11), bg=BG_COLOUR)
        self.savedLabel.pack()

        self.resultsFactLabel = tk.Label(self.frameResults, text="", font=SMALL_FONT, wraplength=800, fg=PURPLE, bg=BG_COLOUR)
        self.resultsFactLabel.pack(pady=5)

        buttonFrame = tk.Frame(self.frameResults, bg=BG_COLOUR)		# small frame, so the two buttons sit side by side
        buttonFrame.pack(pady=5)

        chartButton = tk.Button(buttonFrame, text="Show my scores chart", font=BUTTON_FONT, width=18, bg=YELLOW, fg=BLACK, command=self.showBarChart)
        chartButton.pack(side="left", padx=10)

        menuButton = tk.Button(buttonFrame, text="Return to menu", font=BUTTON_FONT, width=18, bg=LIGHT_GREY, fg=BLACK, command=self.displayMenu)
        menuButton.pack(side="left", padx=10)

    def displayResults(self, fileName):		# f. to display results of each question and the score to the pupil
        score = quizData.calculateScore(self.QUIZ_RESULTS, self.questionNum)
        self.resultsTitleLabel.config(text="Well done for trying, " + self.firstName + "!")
        self.scoreLabel.config(text="You achieved a grade of " + str(score) + "/" + str(quizData.NUM_QUIZ_QUESTIONS) + ".")

        # fill the text box with one line per question answered
        self.resultsText.config(state="normal")		# must be editable to insert text
        self.resultsText.delete("1.0", tk.END)		# "1.0" = line 1, character 0, so the whole box is cleared
        for i in range(self.questionNum):
            self.resultsText.insert(tk.END, "Q" + str(i + 1) + ".  " + quizData.formatResultLine(self.QUIZ_RESULTS[i]) + "\n")
        self.resultsText.config(state="disabled")		# read only (so the pupil can't change their results)

        self.savedLabel.config(text="Your results were saved to " + fileName)
        self.resultsFactLabel.config(text="Loading a maths fact...")
        self.showFrame(self.frameResults)
        self.window.update()		# show the results screen before waiting for the API

        self.resultsFactLabel.config(text=mathsApi.getMathsFact(score))		# fact about the pupil's score at the end of the quiz

    ##############
    # VIEW STATS #
    ##############

    def buildStatsScreen(self):
        self.statsTitleLabel = tk.Label(self.frameStats, text="", font=TITLE_FONT, fg=TEAL, bg=BG_COLOUR)
        self.statsTitleLabel.pack(pady=30)

        self.statsInfoLabel = tk.Label(self.frameStats, text="", font=TEXT_FONT, bg=BG_COLOUR)
        self.statsInfoLabel.pack(pady=10)

        self.attemptCombo = ttk.Combobox(self.frameStats, font=TEXT_FONT, width=35, state="readonly")		# dropdown list, read only so the pupil can only pick a file from the list
        self.attemptCombo.pack(pady=10)

        viewButton = tk.Button(self.frameStats, text="View attempt", font=BUTTON_FONT, width=25, bg=TEAL, fg=WHITE, command=self.viewAttempt)
        viewButton.pack(pady=10)

        chartButton = tk.Button(self.frameStats, text="View quiz progress", font=BUTTON_FONT, width=25, bg=YELLOW, fg=BLACK, command=self.showBarChart)
        chartButton.pack(pady=10)

        menuButton = tk.Button(self.frameStats, text="Return to menu", font=BUTTON_FONT, width=15, bg=LIGHT_GREY, fg=BLACK, command=self.displayMenu)
        menuButton.pack(pady=30)

    def displayStats(self):		# f. for filling the dropdown with this pupil's attempt files, then showing the stats screen
        fileNames = quizData.listAttemptFiles(self.firstName)
        self.attemptCombo.config(values=fileNames)		# list of choices in the dropdown
        self.statsTitleLabel.config(text=self.firstName + "'s Quiz stats")
        if len(fileNames) == 0:
            self.attemptCombo.set("")		# nothing to choose
            self.statsInfoLabel.config(text="You have no saved quiz attempts yet, take the quiz first!")
        else:
            self.attemptCombo.current(0)		# select the newest attempt
            self.statsInfoLabel.config(text="Choose one of your " + str(len(fileNames)) + " quiz attempts:")
        self.showFrame(self.frameStats)

    def viewAttempt(self):		# f. for showing the chosen attempt file in a pop-up window
        fileName = self.attemptCombo.get()
        if fileName == "":		# no attempts yet
            messagebox.showinfo("No attempts", "You have no saved quiz attempts yet.")
            return
        try:
            contents = quizData.readAttemptFile(fileName)
        except OSError:
            messagebox.showerror("Error", "Error opening " + fileName)
            return

        popup = tk.Toplevel(self.window)		# new window on top of the main one
        popup.title(fileName)
        popup.config(bg=BG_COLOUR)

        attemptText = tk.Text(popup, font=SMALL_FONT, width=50, height=26)
        attemptText.insert("1.0", contents)
        attemptText.config(state="disabled")		# read only
        attemptText.pack(padx=10, pady=10)

        closeButton = tk.Button(popup, text="Close", font=BUTTON_FONT, width=10, bg=LIGHT_GREY, fg=BLACK, command=popup.destroy)		# destroy() closes only the pop-up
        closeButton.pack(pady=10)

    def showBarChart(self):		# f. for a bar chart of this pupil's quiz scores (based on the lecturer's bar chart example)
        scores = []		# percentage of each attempt
        labels = []		# date of each attempt, along the bottom of the chart
        totals = []		# total score shown above each bar

        fileNames = quizData.listAttemptFiles(self.firstName)
        fileNames.reverse()		# oldest first, so the chart reads left to right
        for fileName in fileNames:
            try:
                contents = quizData.readAttemptFile(fileName)
            except OSError:
                continue		# skip a file that can't be opened
            score, maximum = quizData.readScore(contents)
            if score != -1:		# -1 means no grade line was found
                scores.append(score / maximum * 100)		# convert to a percentage
                totals.append(str(score) + "/" + str(maximum))
                labels.append(str(len(scores)) + ". " + quizData.attemptDate(fileName))		# number in front, so two attempts in the same minute still get their own bar

        if len(scores) == 0:
            messagebox.showinfo("No scores", "No quiz totals could be found.")
            return

        # create chart window
        chartWindow = tk.Toplevel(self.window)
        chartWindow.title("Quiz score progress")
        chartWindow.geometry("750x500")

        # create matplotlib figure
        fig, ax = plt.subplots(figsize=(7.5, 5))		# size in inches, 7.5 x 5 at 100 dots per inch fills the 750x500 window
        bars = ax.bar(labels, scores, color=TEAL)
        ax.set_title(self.firstName + "'s Quiz score progress")
        ax.set_xlabel("Quiz attempt date")
        ax.set_ylabel("Score (%)")
        ax.set_ylim(0, 110)		# y axis 0 to 110, above 100 to leave space for totals
        ax.grid(axis="y", linestyle="--", alpha=0.5)		# dashed horizontal lines only

        for bar, total in zip(bars, totals):		# zip pairs each bar with its total
            ax.text(bar.get_x() + bar.get_width() / 2, bar.get_height() + 2, total, ha="center", fontsize=10)		# total above the middle of the bar

        plt.setp(ax.get_xticklabels(), rotation=30, ha="right")		# slant dates so they don't overlap
        fig.tight_layout()

        # embed chart in a tkinter window
        canvas = FigureCanvasTkAgg(fig, master=chartWindow)
        canvas.draw()
        canvas.get_tk_widget().pack(fill="both", expand=True)

        # also close the matplotlib figure when the window closes
        chartWindow.protocol("WM_DELETE_WINDOW", lambda: (plt.close(fig), chartWindow.destroy()))

    ########
    # QUIT #
    ########

    def quitProgram(self):
        if self.firstName == "":		# quit before a name was entered
            message = "Thank you for using the tables learning system. Goodbye!"
        else:
            message = "Thank you for using the tables learning system, " + self.firstName + ". See you soon!"
        messagebox.showinfo("Goodbye!", message)
        self.window.destroy()		# closes the window and ends main loop 

########
# MAIN #
########

if __name__ == "__main__":		# only runs when file is run directly, not when imported
    window = tk.Tk()		# main window
    window.title("Tables learning system")
    width = 1000
    height = 600

    screen_width = window.winfo_screenwidth()		# width of the screen
    screen_height = window.winfo_screenheight()		# height of the screen

    # calculate the starting x and y coordinates, so the window is centred
    x = (screen_width/2) - (width/2)
    y = (screen_height/2) - (height/2)

    window.geometry("%dx%d+%d+%d" %(width, height, x, y))
    window.resizable(0, 0)		# fixed size, so the layout never breaks
    window.config(bg=BG_COLOUR)

    app = TablesApp(window)		# object of the TablesApp class, builds all screens
    window.protocol("WM_DELETE_WINDOW", app.quitProgram)		# the X button also says goodbye
    window.mainloop()		# waits for button presses until the window is closed