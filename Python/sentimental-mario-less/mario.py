while True:
    height = input("Height: ")
    if height in range(1, 9):
        break

# Range from 1 to height (inclusive)
end = height + 1
for i in range(1, end):
    print(" " * end - i + "#" * i)
