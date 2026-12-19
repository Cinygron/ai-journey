def even(n):
    for i in range(0,n+1):
        if i%2==0:
            yield i
print(list(even(10)))

def fib_gen():
    a,b=0,1
    while True:
        yield a
        a,b=b,a+b
g=fib_gen()
for _ in range(10):
    print(next(g),end=" ")

