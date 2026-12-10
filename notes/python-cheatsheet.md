# Python 速查表

> 用法：忘了就查。只写你记不住的；每条格式 = **作用 | 写法 | 示例**。
> 每周更新一次，把新踩的坑加进来。

---

## list（可变、有序、可重复）

| 作用 | 写法 | 示例 |
| --- | --- | --- |
| 删除末尾 | `pop()` | `last = nums.pop()` |
| 排序（原地） | `sort()` | `nums.sort()` |
| 切片 | `[start:end]` | `nums[1:3]` |
| 长度 | `len(x)` | `len(nums)` |
| 是否存在 | `x in list` | `3 in nums` |

**我的例子**：

```python
nums = [3, 1, 2]
nums.append(4)
print(nums)        # [3, 1, 2, 4]
```

---

## tuple（不可变、有序）

| 作用 | 写法 | 示例 |
| --- | --- | --- |
| 创建 | `(a, b)` | `point = (3, 5)` |
| 解包 | `x, y = t` | `x, y = point` |
| 单元素 | `(x,)` | `one = (1,)` |
| 当字典 key | `d[t]` | `d[(1, 2)] = "点"` |

**我的例子**：

```python
point = (3, 5)
x, y = point
print(x, y)        # 3 5
```

---

## dict（键值对、哈希）

| 作用 | 写法 | 示例 |
| --- | --- | --- |
| 取值（安全） | `get(k, 默认)` | `d.get("a", 0)` |
| 赋值/新增 | `d[k] = v` | `d["b"] = 2` |
| 遍历键值 | `items()` | `for k, v in d.items():` |
| 所有键 | `keys()` | `list(d.keys())` |
| 删除 | `pop(k)` | `d.pop("a")` |
| 是否存在 | `k in d` | `"a" in d` |

**我的例子**：

```python
freq = {}
for w in "a b a".split():
    freq[w] = freq.get(w, 0) + 1
print(freq)        # {'a': 2, 'b': 1}
```

---

## set（无序、不重复）

| 作用 | 写法 | 示例 |
| --- | --- | --- |
| 创建 | `{1, 2}` / `set()` | `s = {1, 2, 3}` |
| 添加 | `add(x)` | `s.add(4)` |
| 删除 | `remove(x)` | `s.remove(4)` |
| 交集 | `&` | `a & b` |
| 并集 | `\|` | `a \| b` |
| 差集 | `-` | `a - b` |
| 去重 | `set(list)` | `set([1,1,2])` |

**我的例子**：

```python
a = {1, 2, 3}
b = {3, 4}
print(a & b)       # {3}
```

---

## str（不可变、有序）

| 作用 | 写法 | 示例 |
| --- | --- | --- |
| 拼接 | `join()` | `",".join(["a","b"])` → `"a,b"` |
| 去空白 | `strip()` | `" x ".strip()` → `"x"` |
| 替换 | `replace(a, b)` | `"a-b".replace("-", "_")` |
| 查找 | `find(x)` | `"abc".find("b")` → 1 |
| 开头/结尾 | `startswith/endswith` | `"a.py".endswith(".py")` |
| 大小写 | `lower/upper` | `"A".lower()` → `"a"` |

**我的例子**：

```python
text = "  Hello World  "
print(text.strip().lower())    # hello world
```

---

## 文件与异常（模板）

```python
# 读
with open("a.txt", "r", encoding="utf-8") as f:
    text = f.read()

# 写
with open("a.txt", "w", encoding="utf-8") as f:
    f.write("hello\n")

# 异常
try:
    with open("no.txt", "r", encoding="utf-8") as f:
        print(f.read())
except FileNotFoundError:
    print("文件不存在")
```

---

## 我踩过的坑

- `list.len` ❌，应该是 `len(list)`；
- `freq[word].get(...)` ❌，应该是 `freq.get(word, 0)`；
- `return` 写在循环里会提前结束函数；
- 空列表 `arr[0]` 会 IndexError。

---

## 待补

- [ ] 每类补 2 条你今天新学的；
- [ ] 写一个自己的「坑」；
- [ ] 检查一遍：能不能只看这张表写出 word_count。
