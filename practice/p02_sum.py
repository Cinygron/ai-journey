
def sum_of_squares(n):
    sum = 0
    for i in range(1, n + 1):
        sum += i
        if i == n:
         return sum
print(sum_of_squares(100))