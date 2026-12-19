n, m = map(int, input().split())

main = {}      # (i-j, 值) -> 出现次数
anti = {}      # (i+j, 值) -> 出现次数

pairs = 0

for i in range(n):
    row = list(map(int, input().split()))
    for j, v in enumerate(row):
        # 这个格子之前，同斜线同值的有多少个，就能配成多少对
        pairs += main.get((i - j, v), 0)
        pairs += anti.get((i + j, v), 0)

        main[(i - j, v)] = main.get((i - j, v), 0) + 1
        anti[(i + j, v)] = anti.get((i + j, v), 0) + 1

print(pairs * 2)