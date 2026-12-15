word = input()


def word_check(word):
    freq = {}
    for ch in word:
        freq[ch] = freq.get(ch, 0) + 1

    best = max(freq.values())
    letters = sorted(ch for ch, c in freq.items() if c == best)

    print(letters[0])
    print(best)


word_check(word)
