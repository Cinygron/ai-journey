import re


def add(a, b):
    return a + b


def sub(a, b):
    return a - b


def mul(a, b):
    return a * b


def div(a, b):
    if b == 0:
        return None
    return a / b


def main():
    while True:
        text = input("请输入（如 3 + 4 或 3+4，q 退出）：").strip()
        if text == "q":
            print("再见")
            break

        # 同时支持 "3 + 4" 和 "3+4"：按运算符切，去掉空串
        parts = [p for p in re.split(r'\s*([+\-*/])\s*', text) if p != '']
        if len(parts) != 3:
            print("错误：输入格式不正确")
            continue

        try:
            a = float(parts[0])
            b = float(parts[2])
        except ValueError:
            print("错误：输入格式不正确")
            continue

        op = parts[1]
        if op == "+":
            print(f"= {add(a, b)}")
        elif op == "-":
            print(f"= {sub(a, b)}")
        elif op == "*":
            print(f"= {mul(a, b)}")
        elif op == "/":
            result = div(a, b)
            if result is None:
                print("错误：除数不能为 0")
            else:
                print(f"= {result}")
        else:
            print("错误：不支持的运算符")


if __name__ == "__main__":
    main()
