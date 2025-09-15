def compute_grade(txt):
    W = 0
    S = 0
    L = 0

    for letter in txt:
        if letter == ['.', '?', '!']:
            S += 1
        elif letter == ' ':
            W += 1
        elif isalpha()


text = input("Text: )
grade = compute_grade(text)
