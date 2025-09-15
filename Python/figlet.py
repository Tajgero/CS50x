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

# if len(argv) not in [1, 3]:
#     exit()

# if argv[1]:
#     if (argv[1] != "-f" or argv[1] != "--font") and not argv[2]:
#         exit()

if not check_cli():
    print("Invalid usage")
    exit()

txt = input("Text: ")

figlet = Figlet()
fonts = figlet.getFonts()

try:
    if argv[2] in fonts:
        figlet.setFont(font=argv[2])
    else:
        print("Invalid usage")
        exit()
except:
    figlet.setFont(font='slant')

print(figlet.renderText(txt))

