nums=[3,1,4,1,5,9,2,6]
def max_min(nums):
    max_num = nums[0]
    min_num = nums[0]
    for num in nums:
        if num > max_num:
            max_num = num
        if num < min_num:
            min_num = num
    return max_num, min_num
def avg(nums):
    total = 0
    for num in nums:
        total += num
    return total / len(nums)
mx, mn = max_min(nums)
print(f"max={mx}, min={mn}, avg={avg(nums):.2f}")