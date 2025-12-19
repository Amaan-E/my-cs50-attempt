from cs50 import get_int

while (True):
    n = get_int("Height: ")
    # if n >= 1 and n <= 8:
    if n in range(1, 9):
        break

for i in range(n):
    for _ in range(n - 1, i, -1):
        print(" ", end="")
    print("#" * (i + 1), end="")  # print("#", sep='', end="")
    print("  ", end="", sep='')  # python prints extra space by default
    print("#" * (i + 1), end="")
    print()
