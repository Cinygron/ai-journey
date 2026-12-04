arr = [1, 2, 2, 3, 1, 4]
result = []
for x in arr:
    if x not in result:
        result.append(x)
print(result)