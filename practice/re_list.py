list=[1,2,3]
j=0
for n in range(len(list)-1,-1,-1):
   if j>=n:
      break
   list[j],list[n]=list[n],list[j] 
   j+=1