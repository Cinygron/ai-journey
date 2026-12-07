text="the cat and the dog and the bird"
words=text.split()
freq={}
for w in words:
        freq[w]=freq.get(w,0)+1
top3 = sorted(freq.items(), key=lambda x: x[1], reverse=True)[:3]

for w, c in top3:
    print(f"{w}:{c}")