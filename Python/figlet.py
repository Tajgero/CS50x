from pyfiglet import Figlet
from sys import argv, exit

def check_cli():
    if len(argv) in [1]:
        return True
    elif len(argv) == 3:
        if argv[1] in ["-f", "--font"]:
            return True
    else:
        return False

if not check_cli():
    print("Invalid usage")
    exit()

figlet = Figlet()
fonts = figlet.getFonts()

try:
    if argv[2] in fonts:
        figlet.setFont(font=argv[2])
    else:
        print("Invalid usage")
        exit()
except IndexError:
    figlet.setFont(font='slant')

txt = input("Text: ")
print(figlet.renderText(txt))

