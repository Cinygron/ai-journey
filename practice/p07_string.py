s = input("请输入一行字符串：")

letters = digits = spaces = others = 0
for ch in s:
    if ch.isalpha():
        letters += 1
    elif ch.isdigit():
        digits += 1
    elif ch.isspace():
        spaces += 1
    else:
        others += 1

print(f"字母 {letters}，数字 {digits}，空格 {spaces}，其他 {others}")