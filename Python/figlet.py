from pyfiglet import Figlet
from sys import argv, exit

if len(argv) not in [1, 3] and (argv[1] != "-f" or argv[1] != "--font"):
    exit()
if argv[1]:
    if argv[1] != "-f" or argv[1] != "--font":
        exit()



f = Figlet(font='slant')
print f.renderText('text to render')


