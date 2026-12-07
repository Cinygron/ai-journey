text = "the quick brown fox jumps over the lazy dog the dog barks and the fox runs"


def word_count(text):
    words = text.lower().split()
    freq = {}
    for word in words:
        freq[word] = freq.get(word, 0) + 1
    return words, freq


words, freq = word_count(text)

print("总单词数：", len(words))
print("不同单词数：", len(freq))

top5 = sorted(freq.items(), key=lambda x: (-x[1], x[0]))[:5]
for w, c in top5:
    print(f"{w}:{c}")
