import csv
import sys


def main():

    # Check for command-line usage
    if len(sys.argv) != 3:
        print("Usage: dna.py [].csv [].txt")
        sys.exit(1)

    # Read database file into a variable
    database = []
    try:
        with open(sys.argv[1]) as file:
            for row in csv.DictReader(file):
                database.append(row)
    except FileNotFoundError:
        print(f"{sys.argv[1]} could not be opened.")

    # Read DNA sequence file into a variable
    try:
        with open(sys.argv[2]) as txt:
            dna_sequence = txt.read()
    except FileNotFoundError:
        print(f"{sys.argv[2]} could not be opened.")

    # Find longest match of each STR in DNA sequence
    # Check database for matching profiles

    # Logic:
    # pass keys row by row
    # if in each column of list/dictionary:
    #     key's value matches longest_run:
    #         print name

    for row in database:
        # Reset value of match on every iteration for each row.
        match = True
        for col in row:
            # I don't need to pass the first column to the function.
            if not col == "name":
                # csv.DictReader actually reads the integers as string into dictionary(cs50.ai helped with this.).
                if not longest_match(dna_sequence, col) == int(row[col]):
                    match = False
        if match == True:
            print(row["name"])
            sys.exit(0)

    # This part only executes if no match was found.
    print("No match")
    sys.exit(0)

    return


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()
