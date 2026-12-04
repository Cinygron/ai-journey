def is_palindrome(n):
    s = str(n)            
    return s == s[::-1]   

n = int(input("输入一个整数："))
print(is_palindrome(n))