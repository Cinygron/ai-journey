with open("practice/demo.txt", "w", encoding="utf-8") as f:
    f.write("第一行\n")
    f.write("第二行\n")
    f.write("第三行\n")
with open("practice/demo.txt", "r", encoding="utf-8") as f:
    lines = f.readlines()

print(lines)
print("行数：", len(lines))
try:
    with open("practice/no_such_file.txt", "r", encoding="utf-8") as f:
        print(f.read())
except FileNotFoundError:
    print("文件不存在，请检查路径")