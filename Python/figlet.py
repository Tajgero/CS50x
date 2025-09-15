from pyfiglet import Figlet
from sys import argv, exit

if len(argv) not in [1, 3] or argv[1] not in ['-f', '--font']:
    raise Exception("Check arguments")

f = Figlet(font='slant')
print f.renderText('text to render')


