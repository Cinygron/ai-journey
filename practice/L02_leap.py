list=[1, 2, 3, 4, 5]
def blush():
    count=0
    for i in range(len(list)-1,0,-1):
        if count>=i:
            break
        list[count],list[i]=list[i],list[count]
        count+=1
blush()
print(list)
