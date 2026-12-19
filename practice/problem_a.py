def digit_sum(n, base):
    s = 0
    while n > 0:
        s += n % base
        n //= base
    return s


count = 0
for n in range(1, 2025):
    if digit_sum(n, 2) == digit_sum(n, 4):
        count += 1

print(count)
