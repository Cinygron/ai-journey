def digit_sum():
    count=0
    for n in range(1,2025):
        x=sum(int(ch)for ch in bin(n)[2:])
        f=n
        sum1=0
        while(f):
            sum1+=f%4
            f//=4
        if x==sum1:
            count+=1
    return count        
mod=10**9+7
ans=(pow(9,10000,mod)-2*pow(8,10000,mod)+pow(7,10000,mod))%mod
print(ans)
print(digit_sum())

        
