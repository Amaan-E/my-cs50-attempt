from string import ascii_lowercase
from cs50 import get_string

text = get_string("Text: ")

# Your program should count the number of letters, words, and sentences in the text.
# You may assume that a letter is any lowercase character from a to z or any uppercase
# character from A to Z, any sequence of characters separated by spaces should count as
# a word, and that any occurrence of a period, exclamation point, or question mark
# indicates the end of a sentence.

letters = 0
words = 1  # last word won't have another space
sentences = 0

for char in text.lower():
    if char in ascii_lowercase:  # The lowercase letters 'abcdefghijklmnopqrstuvwxyz'
        letters += 1
    elif char == ' ':
        words += 1
    elif char in {'.', '!', '?'}:
        sentences += 1

# Coleman-Liau index
# index = 0.0588 * L - 0.296 * S - 15.8
#  where L is the average number of letters
#  per 100 words in the text, and S is the average number
#  of sentences per 100 words in the text.
index = 0.0588 * (letters / words) * 100 - 0.296 * (sentences / words) * 100 - 15.8
# Checks for grade levels.
if index < 1:
    print("Before Grade 1")
# elif index >= 1 and index < 16:
elif round(index) in range(1, 16):
    # Rounds to nearest integer and display it.
    print(f"Grade {int(round(index))}")
else:  # if index >= 16:
    print("Grade 16+")
