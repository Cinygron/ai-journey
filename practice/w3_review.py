nums=[1,2,2,3,1]
freq={}
for x in nums:
    freq[x]=freq.get(x,0)+1
print(freq)

arr=[1,2,2,3,1,4]
result=[]
for x in arr:      
    if x not in result:
     result.append(x)
print(result)


text="a b c"
words=text.split()
i=len(words)-1
for x in range(len(words) // 2):
    words[x], words[i] = words[i], words[x]
    i -= 1
print(" ".join(words))

    