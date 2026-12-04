n=int (input("请输入一个整数:"))
def factorial(n):
  if (n<0):
    return "负数没有阶乘"
  elif (n==0):
    return 1
  else:
    sum=1
    for i in range(1,n+1):
      sum=sum*i
    return sum
print(factorial(n))