class Jar:
    def __init__(self, capacity=12):
        if capacity

    def __str__(self):
        ...

    def deposit(self, n):
        ...

    def withdraw(self, n):
        ...

    @property
    def capacity(self):
        ...

    @property
    def size(self):
        ...

def main():
    jar = Jar()
    print(str(jar.capacity))
    jar.deposit(2)
    print(str(jar))
    jar.withdraw(1)
    print(str(jar))

if __name__ == '__main__':
    main()
