def sum1_pro():
 count = 0
 for n in range(1, 2025):
    b = sum(int(ch) for ch in bin(n)[2:])
    x = n
    q = 0
    while x > 0:
        q += x % 4
        x //= 4
    if b == q:
        count += 1
 return count   

MOD = 10**9 + 7
ans = (pow(9, 10000, MOD) - 2 * pow(8, 10000, MOD) + pow(7, 10000, MOD)) % MOD
print(ans)  
print(sum1_pro())

                    
                