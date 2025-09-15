from pyfiglet import Figlet
from sys import argv, exit

if len(argv) not in [1, 3]:
    exit()
if argv[1]:
    if (argv[1] != "-f" or argv[1] != "--font") and not argv[2]:
        exit()

txt = input("Text: ")

f = Figlet(font='slant')
print f.renderText('text to render')


