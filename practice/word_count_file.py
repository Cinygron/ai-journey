from pathlib import Path

base = Path(__file__).parent
input_path = base / "input.txt"
output_path = base / "result.txt"


def word_count(text):
    words = text.lower().split()
    freq = {}
    for w in words:
        freq[w] = freq.get(w, 0) + 1
    return words, freq


try:
    text = input_path.read_text(encoding="utf-8")
except FileNotFoundError:
    print("input.txt 不存在")
else:
    words, freq = word_count(text)

    lines = [
        f"总单词数：{len(words)}",
        f"不同单词数：{len(freq)}",
    ]
    top5 = sorted(freq.items(), key=lambda x: (-x[1], x[0]))[:5]
    for w, c in top5:
        lines.append(f"{w}:{c}")

    output_path.write_text("\n".join(lines), encoding="utf-8")
    print("已写入 result.txt")
