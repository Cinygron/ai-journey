squares = [x * x for x in range(1, 21)]
evens = [x for x in squares if x % 2 == 0]
one_line = [x * x for x in range(1, 21) if (x * x) % 2 == 0]
print(squares)
print(evens)
print(one_line)