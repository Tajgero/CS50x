import csv
import sys


def main():

    # Check for command-line usage
    if len(sys.argv) > 3 or len(sys.argv) == 1:
        raise Exception("Wrong number of arguments")

    # Read database file into a variable
    with open(sys.argv[1], "r") as f:
        reader = csv.DictReader(f)
        database = [data for data in reader]

    # Read DNA sequence file into a variable
    with open(sys.argv[2], "r") as f:
        seq = f.read()

    # Find longest match of each STR in DNA sequence
    for person in database:
        name = person['name']
        STRs = tuple(person.keys())[1:]
        check = list() # [name, STR, found_STR_n, original_STR_n]
        for STR in STRs:
            longest = longest_match(seq, STR)
            check.append([name, STR, longest, int(person[STR])])
            # print(name, STR, longest, person[STR])

        print(check[-1])
        # Check database for matching profiles
        if all(check[-1] == check[-2] for STR in check):
            print(name)
            return name

    print("No match")
    # print(database)
    return False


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

if __name__ == '__main__':
    main()
