while True:
    try:
        height = int(input("Height: "))
    except:
        continue
    if height in range(1, 9):
        break

# Range from 1 to height (inclusive)
end = height + 1
for i in range(1, end):
    print(" " * (end - i - 1) + "#" * i, end='')
    print("  ", end='')
    print("#" * i)
