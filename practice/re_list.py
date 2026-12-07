nums=[1,2,3]
n=0
for i in range(len(nums)-1,0,-1):
    if n>=i:
        break
    nums[n],nums[i]=nums[i],nums[n]
    n+=1
print(nums)