import json
from pathlib import Path


class Contact:
    def __init__(self, name, phone):
        self.name = name
        self.phone = phone

    def to_dict(self):
        return {"name": self.name, "phone": self.phone}


class AddressBook:
    def __init__(self):
        self.contacts = {}          # name -> Contact

    def add(self, contact):
        self.contacts[contact.name] = contact

    def find(self, name):
        return self.contacts.get(name)

    def delete(self, name):
        if name in self.contacts:
            del self.contacts[name]
            return True
        return False

    def save(self, path):
        data = [c.to_dict() for c in self.contacts.values()]
        with open(path, "w", encoding="utf-8") as f:
            json.dump(data, f, ensure_ascii=False, indent=2)

    def load(self, path):
        try:
            with open(path, "r", encoding="utf-8") as f:
                data = json.load(f)
        except FileNotFoundError:
            return
        except json.JSONDecodeError:
            print("通讯录文件格式错误")
            return
        self.contacts = {
            item["name"]: Contact(item["name"], item["phone"])
            for item in data
        }


def main():
    path = Path(__file__).parent / "contacts.json"
    book = AddressBook()
    book.load(path)

    book.add(Contact("张三", "13800000000"))
    book.add(Contact("李四", "13900000000"))
    print(book.find("张三").phone)     # 13800000000
    book.delete("李四")

    book.save(path)

    book2 = AddressBook()
    book2.load(path)
    for c in book2.contacts.values():
        print(c.name, c.phone)


if __name__ == "__main__":
    main()
