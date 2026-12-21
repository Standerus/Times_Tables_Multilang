# Python Twelve Times Tables Project, Maths API | Hugo Standera | Last Modified: 20/12/2026
# Connects to the Wolfram Alpha API for a maths fact about a number. Kept in its own file so the API code is separate from the GUI code

import os		# for reading the app ID from an environment variable
import requests		# library for sending HTTP requests to the API (pip install requests)

WOLFRAM_API_URL = "https://api.wolframalpha.com/v2/query"		# address of the Wolfram Alpha API
APP_ID = os.environ.get("WOLFRAM_APP_ID", "")		# set WOLFRAM_APP_ID before running, so the key is never stored in the code
FALLBACK_FACT = "Unable to load a maths fact right now."		# shown if the API can't be reached

#############
# API QUERY #
#############

def queryWolfram(question):		# f. for asking Wolfram Alpha a question
    params = {		# dictionary of key:value pairs, requests adds these to the end of the URL
        "input": question,
        "appid": APP_ID,
        "format": "plaintext",		# answers as text, not images
        "output": "JSON"
    }
    try:
        response = requests.get(WOLFRAM_API_URL, params=params, timeout=5)		# wait 5 seconds max, so the GUI never freezes for long!
        response.raise_for_status()		# turns a bad reply (e.g. 403, 500) into an error
        return response.json()		# convert the JSON reply into a dictionary
    except requests.exceptions.RequestException:		# if no internet, timeout or bad reply
        return {}		# empty dictionary, so getMathsFact knows it failed

def getMathsFact(number):		# f. for getting a fact about a number
    if APP_ID == "":		# no app ID set, so skip the API call
        return FALLBACK_FACT
    data = queryWolfram(str(number))
    queryResult = data.get("queryresult", {})		# returns {} instead of crashing if the key is missing
    if not queryResult.get("success"):		# error, if bad app ID or no answer
        return FALLBACK_FACT

    # Wolfram sends back a list of "pods", each pod is one section of the answer with a title
    for pod in queryResult.get("pods", []):
        title = pod.get("title", "")
        if "propert" in title.lower():		# the "Properties" pod has the facts, lower() so the case won't matter
            for subpod in pod.get("subpods", []):
                text = subpod.get("plaintext")
                if text:		# skip empty answers
                    return "Did you know? " + text.replace("\n", " ")		# newlines swapped for spaces, so the fact fits on one line

    return FALLBACK_FACT		# no properties found for this number

########
# TEST #
########

if __name__ == "__main__":		# only true when file is run on its own, not when imported by GUI
    print(getMathsFact(7))		# quick test of API