text="the cat the dog"
n=text.split()
freq={}
for i in n:
        freq[i]=freq.get(i,0)+1
print(freq)