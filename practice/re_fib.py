memo = {}
def fib(n):
    if n < 2:
        return n
    if n in memo:
        return memo[n]
    memo[n] = fib(n - 1) + fib(n - 2)   # 不要 if n > 2
    return memo[n]

print(fib(0), fib(1), fib(2), fib(10))   # 0 1 1 55