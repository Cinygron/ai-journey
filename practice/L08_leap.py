def stats(nums):
    mn = nums[0]        
    mx = nums[0]        
    total = 0           
    for x in nums:      
        if x < mn:
            mn = x      
        if x > mx:
            mx = x      
        total += x      
    return mn, mx, total / len(nums)  

mn, mx, avg = stats([2, 4, 6])  
print(mn, mx, avg)               