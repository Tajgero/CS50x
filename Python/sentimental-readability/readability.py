def compute_grade(txt):
    W = 1
    S = 0
    L = 0

    for letter in txt:
        if letter in ['.', '?', '!']:
            S += 1
        elif letter == ' ':
            W += 1
        elif letter.isalpha():
            L += 1

    ML = (L / W) * 100
    MS = (S / W) * 100

    return round(0.0588 * ML - 0.296 * MS - 15.8)


text = input("Text: ")
grade = compute_grade(text)

if grade >= 16:
    print("Grade 16+")
elif grade < 1:
    print("Before Grade 1")
else:
    print(f"Grade {grade}")
