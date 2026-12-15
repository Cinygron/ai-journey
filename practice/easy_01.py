a,b=map(int,input().split())
print(a+b)

n=int(input())
sum1=0
for i in range(1,n+1):
    sum1+=i
print(sum1)


a=input()
count1=0
count2=0
for ch in a:
  if ch.isalpha():
     count1+=1
  if ch.isdigit():
     count2+=1
print(count1, count2)

count=0
for i in range(1,2021):
   count+=str(i).count("2")
print(count)