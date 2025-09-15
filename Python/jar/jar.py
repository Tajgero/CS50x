class Jar:
    def __init__(self, capacity=12):
        if capacity is not int and capacity < 0:
            raise ValueError()
        self.capacity = capacity
        self.cookies = 0

    def __str__(self):
        return f"{"@" * self.cookies}"

    def deposit(self, n):
        if self.cookies > self.capacity:
            raise ValueError()
        self.cookies += n

    def withdraw(self, n):
        if n > self.cookies:
            raise ValueError()
        self.cookies -= n

    @property
    def capacity(self):
        return self.cookies

    @property
    def size(self):
        return len(self.cookies)

def main():
    jar = Jar()
    print(str(jar.capacity))

    jar.deposit(2)
    print(str(jar))

    jar.withdraw(1)
    print(str(jar))

if __name__ == '__main__':
    main()
