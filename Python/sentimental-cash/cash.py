while True:
    try:
        cash = float(input("Money: "))
    except ValueError:
        continue

    if cash < 0:
        continue

    break

# Code
quarter = 0
dime = 0
nickel = 0
pennie = 0

quarter = cash // 0.25
cash -= quarter * 0.25
cash = round(cash, 2)

dime = cash // 0.10
cash -= dime * 0.10
cash = round(cash, 2)

nickel = cash // 0.05
cash -= nickel * 0.05
cash = round(cash, 2)

pennie = cash // 0.01
cash -= pennie * 0.01

coins = int(quarter + dime + nickel + pennie)

print(coins)

