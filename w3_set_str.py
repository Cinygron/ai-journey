nums=[1,2,2,3,1]
print(list(set(nums)))

a,b={1,2,3},{3,4}
print(a&b,a |b,a-b)

print(2 in a)

text="a b c"
print(" ".join(text.split()[::-1]))

print(" hello ".strip().lower())

print("a-b-c".replace("-","_"))

print("a-py".endswith(".py"))

import math
print(math.sqrt(16))

from math import pi
print(pi)

def add(a,b):
    return a+b

import mytools
print(mytools.add(1,2))