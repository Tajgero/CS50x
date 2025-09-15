def card_input():
    while True:
        try:
            card = input("Card number: \n")
            int(card)
        except ValueError:
            continue

        return card

def Luhn_alg(card):
    # Multiplication
    tmp = card[:-1]
    second_to_last = tmp[::-2]
    remaining = card[::-2]
    counter = 0

    for digit in second_to_last:
        digit = int(digit)
        digit *= 2
        while digit >= 10:
            number = str(digit)
            suma = 0
            for digit in number:
                suma += int(digit)
            digit = suma

        counter += digit

    # Add remaining to counter
    suma = 0
    for digit in remaining:
        suma += int(digit)

    check = suma + counter
    if check % 10 == 0:
        return True
    else:
        return False

if __name__ == '__main__':
    card = card_input()
    start_digits = int(card[:2])
    if Luhn_alg(card):
        if start_digits in [34, 37] and len(card) == 15:
            print("AMEX")
        elif start_digits in range(51, 56) and len(card) == 16:
            print("MASTERCARD")
        elif start_digits // 10 == 4 and len(card) in [13, 16]:
            print("VISA")
        else:
            print("INVALID")
    else:
        print("INVALID")
