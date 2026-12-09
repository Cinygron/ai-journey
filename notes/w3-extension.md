# W3 扩展包：为 LLM 工程铺路

> 原则：每个扩展都对应未来 LLM 工程里的一个真实场景。
> 安排：W3 每天 30–45 分钟，不挤占主线任务。

---

## 1. JSON / JSONL（优先级最高）

**学什么**

```python
import json

config = json.load(open("config.json", encoding="utf-8"))
json.dump(config, open("out.json", "w", encoding="utf-8"), ensure_ascii=False, indent=2)

# JSONL：一行一个 JSON
for line in open("data.jsonl", encoding="utf-8"):
    item = json.loads(line)
```

**为什么和 LLM 有关**

- 模型配置、训练参数都是 JSON；
- 微调数据集的标准格式是 **JSONL**（一行一条样本）；
- 你以后读数据集、写评测结果，天天用。

**练习**：写 `config.json`（模型名、学习率、batch_size），读出来打印；再造 3 行 JSONL 样本，逐行解析。

---

## 2. collections：Counter / defaultdict / deque

```python
from collections import Counter, defaultdict, deque

Counter("hello")            # 词频统计一行搞定
defaultdict(int)            # 字典默认值，计数不用 get
deque()                     # 双端队列，BFS / 滑动窗口
```

**为什么和 LLM 有关**

- 词频统计 → **BPE 分词器**的核心；
- `deque` → BFS、KV cache 的队列模拟；
- `defaultdict` → 构建词表、邻接表。

**练习**：用 `Counter` 重写单词统计；用 `defaultdict(list)` 建一个「首字母 → 单词列表」的索引。

---

## 3. 生成器与流式处理

```python
def read_lines(path):
    with open(path, encoding="utf-8") as f:
        for line in f:          # 一次只读一行，不占内存
            yield line.strip()

for line in read_lines("big.txt"):
    ...
```

**为什么和 LLM 有关**

- 数据集动辄几十 GB，不能一次 `read()` 进内存；
- 训练时的 DataLoader 本质就是生成器；
- 流式输出（streaming）也是这个思想。

**练习**：写一个逐行读取、统计行数和词数的函数，要求内存占用恒定。

---

## 4. 正则表达式（re）

```python
import re

re.findall(r"\d+", "a1b22c333")      # ['1', '22', '333']
re.sub(r"[^\w\s]", "", text)          # 去标点
re.split(r"\s+", text)                # 按空白切
```

**为什么和 LLM 有关**

- 文本清洗（去标点、去 HTML、提取邮箱/URL）；
- 评测时抽取答案、匹配格式；
- 日志解析。

**练习**：从一段文本里提取所有邮箱；把标点去掉后做词频统计。

---

## 5. logging 与 argparse

```python
import logging, argparse

logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(message)s")

parser = argparse.ArgumentParser()
parser.add_argument("--input", default="input.txt")
args = parser.parse_args()
```

**为什么和 LLM 有关**

- 训练脚本要记录 loss、学习率、耗时，`print` 不够用；
- 命令行参数是脚本的标准入口（`python train.py --lr 1e-4`）。

**练习**：给 `word_count_file.py` 加 `--input` 参数和日志输出。

---

## 迷你项目：简易 BPE 分词器（W3 周末）

用 `dict` 统计相邻字符对，反复合并最高频的 pair：

```python
# 伪代码
vocab = 初始字符表
for step in range(N):
    统计所有相邻 pair 的频率
    合并频率最高的 pair
    更新词表
```

这是 GPT 分词器（BPE）的简化版，能直接写进简历。

---

## 学习顺序

1. JSONL（半天）
2. Counter / defaultdict / deque（半天）
3. 生成器 + 流式（半天）
4. 正则（半天）
5. logging / argparse（半天）
6. BPE 迷你项目（周末）

## 资源

- Python 官方文档：`json`、`collections`、`re`、`logging`、`argparse`
- Real Python 对应教程
- 《流畅的 Python》第 2、3、5 章（选读）
