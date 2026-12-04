import random

answer = random.randint(1, 100)
found = False
for i in range(1, 8):
    guess = int(input(f"第 {i} 次猜："))
    if guess > answer:
        print("大了")
    elif guess < answer:
        print("小了")
    else:
        print(f"猜对了，用了 {i} 次")
        found = True
        break
if not found:
    print(f"7 次没猜中，答案是 {answer}")