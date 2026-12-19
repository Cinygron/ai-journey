#1.循环写法
t, n = 0, 1
for _ in range(20):
    print(t, end=" ")
    t, n = n, t + n
print()
#2.递归写法
def print_numbers(n):
    if(n<2):
        return n
    else:
        return print_numbers(n-1)+print_numbers(n-2)
#3.记忆化写法
memo = {}
def fib_memo(n):
    if n < 2:
        return n
    if n in memo:
        return memo[n]
    memo[n] = fib_memo(n - 1) + fib_memo(n - 2)
    return memo[n]

def c_to_f(c):
    return c * 9 / 5 + 32

def f_to_c(f):
    return (f - 32) * 5 / 9

c = float(input("摄氏温度："))
print(f"{c:.1f}C = {c_to_f(c):.2f}F")

f = float(input("华氏温度："))
print(f"{f:.1f}F = {f_to_c(f):.2f}C")
print(" ".join(str(print_numbers(i)) for i in range(20)))
print(" ".join(str(fib_memo(i)) for i in range(20)))

import time
for f in (print_numbers, fib_memo):
    s = time.perf_counter()
    f(30)
    print(f.__name__, round(time.perf_counter() - s, 5), "秒")