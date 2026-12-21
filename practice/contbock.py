class ContactBook:
    def __init__(self, filename):
        self.filename = filename
        self.contacts = {}      
        self.load()             

    def add(self, name, phone):
        self.contacts[name] = phone

    def show(self):
        for name, phone in self.contacts.items():
            print(name, phone)

    def save(self):
        with open(self.filename, "w", encoding="utf-8") as f:
            for name, phone in self.contacts.items():
                f.write(name + "," + phone + "\n")
    def find(self, name):
     return self.contacts.get(name)

    def delete(self, name):
     if name in self.contacts:
        del self.contacts[name]
        return True
     return False

    def load(self):
        try:
            with open(self.filename, "r", encoding="utf-8") as f:
                for line in f:
                    if not line.strip():
                        continue
                    name, phone = line.strip().split(",")
                    self.contacts[name] = phone
        except FileNotFoundError:
            pass               

book = ContactBook("contacts.txt")
while True:
    cmd = input("a添加 / l查看 / q退出: ")
    if cmd == "a":
        book.add(input("姓名: "), input("电话: "))
    elif cmd == "l":
        book.show()
    elif cmd == "q":
        book.save()
        break
    elif cmd == "f":
     name = input("姓名: ")
     phone = book.find(name)
     print(phone if phone else "未找到")

    elif cmd == "d":
     name = input("姓名: ")
     if book.delete(name):
        print("已删除")
    else:
        print("未找到")