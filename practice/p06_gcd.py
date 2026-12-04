def gcd(a, b):
    while b != 0:           
        a, b = b, a % b     
    return a                

def lcm(a, b):
    return a * b // gcd(a, b)   

a = int(input("输入 a："))
b = int(input("输入 b："))
print("gcd =", gcd(a, b))
print("lcm =", lcm(a, b))