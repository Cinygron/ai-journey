def c_to_f(c):
    return c * 9 / 5 + 32

def f_to_c(f):
    return (f - 32) * 5 / 9

c = float(input("摄氏温度："))
print(f"{c:.1f}C = {c_to_f(c):.2f}F")

f = float(input("华氏温度："))
print(f"{f:.1f}F = {f_to_c(f):.2f}C")