# ===================================================================================
#   length, checksum, identifying digits of credit cards using Luhn's algorithm.
# ===================================================================================

from re import match


def main():
    while (True):
        n = input(r"Number: ")
        if not match(r"^\d{10,16}$", n) == None:  # cs50.ai helped with the "^\d{13,16}$" pattern
            # ^ - start, $ - end, \d - checks all digits
            break

    n = int(n)
    if checksum(n):
        card_type(n)

# ======================================================================
# checksum
#   Uses Luhn’s Algorithm to verify card and returns length of card.
#       Multiply every other digit by 2, starting with the number’s
#        second-to-last digit, and then add those products’ digits together.
#       Add the sum to the sum of the digits that weren’t multiplied by 2.
#       If the total’s last digit is 0 (or, put more formally, if the
#        total modulo 10 is congruent to 0), the number is valid!
# ======================================================================


def checksum(n):
    length = len(str(n))
    twice = []
    for i in range(length - 2, -1, -2):
        x = int(str(n)[i]) * 2
        # DEBUG: print(f"twice: {x}")
        if x > 9:
            for i in range(len(str(x))):
                twice.append(int(str(x)[i]))
        else:
            twice.append(x)

    once = []
    for i in range(length - 1, -1, -2):
        # DEBUG: print(f"once: {int(str(n)[i])}")
        once.append(int(str(n)[i]))

    s = str(sum(twice) + sum(once))
    if int(s[-1]):
        print("INVALID")
        return False

    return True

# ====================
# card_type
#     American Express uses 15-digit numbers,
#     MasterCard uses 16-digit numbers,
#     Visa uses 13- and 16-digit numbers.
#     All American Express numbers start with 34 or 37.
#     Most MasterCard numbers start with 51, 52, 53, 54, or 55.
#     Visa numbers start with 4.
# ====================


def card_type(n):
    s = str(n)
    card_length = len(s)
    # cs50.ai helped with s[0:2] which slices (creates another list) to 0, 1
    if card_length == 15 and s[0:2] in {"34", "37"}:
        print("AMEX")
    elif card_length == 16 and (s[0] == '5' and int(s[1]) in range(1, 6)):
        print("MASTERCARD")
    elif card_length in {13, 16} and s[0] == '4':
        print("VISA")
    else:
        print("INVALID")


if __name__ == "__main__":
    main()
