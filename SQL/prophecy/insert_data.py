from cs50 import SQL
import csv

# Open database
db = SQL("sqlite:///roster.db")

with open("students.csv", "r") as file:
    reader = csv.DictReader(file)
    for row in reader:
        db.execute("INSERT INTO houses (house) VALUES (?);", row["house"])
        db.execute("INSERT INTO assignments (student, house) VALUES (?, ?);", row["student_name"], row["house"])
