import json
from pathlib import Path

base = Path(__file__).parent

config = {"model": "gpt", "lr": 0.001, "batch_size": 8}
with open(base / "config.json", "w", encoding="utf-8") as f:
    json.dump(config, f, ensure_ascii=False, indent=2)

samples = [
    {"text": "你好", "label": 1},
    {"text": "hello", "label": 0},
]
with open(base / "samples.jsonl", "w", encoding="utf-8") as f:
    for s in samples:
        f.write(json.dumps(s, ensure_ascii=False) + "\n")

with open(base / "samples.jsonl", "r", encoding="utf-8") as f:
    for line in f:
        item = json.loads(line)
        print(item["text"], item["label"])