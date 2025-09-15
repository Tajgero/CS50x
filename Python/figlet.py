from pyfiglet import Figlet
from sys import argv, exit

if len(argv) not in [1, 3]:
    exit()



f = Figlet(font='slant')
print f.renderText('text to render')


