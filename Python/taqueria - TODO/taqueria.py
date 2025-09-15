import sys

store = {
    "Baja Taco": 4.25,
    "Burrito": 7.50,
    "Bowl": 8.50,
    "Nachos": 11.00,
    "Quesadilla": 8.50,
    "Super Burrito": 8.50,
    "Super Quesadilla": 9.50,
    "Taco": 3.00,
    "Tortilla Salad": 8.00
}

counter = 0
while True:
    try:
        item = input("Item: ").strip().lower().title()
    except EOFError:
        sys.exit("\nLeaving...")

    if item in store:
        counter += store[item]
        print(f"Total: ${round(counter, 2)}")

