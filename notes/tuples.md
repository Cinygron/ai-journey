# 元组（tuple）入门

> 为什么现在学：第 8 题 `stats()` 要返回三个值，函数返回多值靠的就是元组；
> 你 L06 里 `scores.items()` 拿到的每个元素也是元组。

---

## 1. 是什么

**有序、不可变**的序列。和列表长得像，但创建后不能改。

```python
t = (1, 2, 3)
print(t[0])      # 1
print(t[-1])     # 3
print(len(t))    # 3
```

---

## 2. 创建

```python
t1 = (1, 2, 3)
t2 = 1, 2, 3          # 括号可以省略，靠逗号识别
t3 = (1,)             # 单元素必须带逗号，否则是 int
t4 = ()               # 空元组
t5 = tuple([1, 2, 3]) # 从列表转
```

**坑**：

```python
x = (1)      # 这是整数 1
y = (1,)     # 这才是元组
print(type(x), type(y))   # <class 'int'> <class 'tuple'>
```

---

## 3. 能做什么，不能做什么

| 操作 | 列表 | 元组 |
| --- | --- | --- |
| 下标 / 切片 | ✅ | ✅ |
| `len` / `in` / `count` / `index` | ✅ | ✅ |
| 遍历 | ✅ | ✅ |
| 修改元素 `t[0] = 9` | ✅ | ❌ `TypeError` |
| `append` / `remove` / `sort` | ✅ | ❌ |
| 作为字典的 key | ❌ | ✅（可哈希） |

```python
t = (1, 2, 3)
t[0] = 9          # TypeError: 'tuple' object does not support item assignment
```

---

## 4. 解包（最常用的特性）

```python
a, b = (1, 2)
print(a, b)       # 1 2

# 交换两个变量，不需要临时变量
a, b = b, a

# 星号解包
first, *rest = (1, 2, 3, 4)
print(first, rest)   # 1 [2, 3, 4]

# 函数返回多值，本质就是返回元组
def stats(nums):
    return min(nums), max(nums), sum(nums) / len(nums)

mn, mx, avg = stats([2, 4, 6])
print(mn, mx, avg)   # 2 6 4.0
```

`return a, b, c` 等价于 `return (a, b, c)`。

---

## 5. 你已经见过元组

```python
scores = {"张三": 85, "李四": 92}

for item in scores.items():
    print(item)          # ('张三', 85)，这就是元组

for name, score in scores.items():   # 直接解包
    print(name, score)

for i, ch in enumerate("abc"):       # (0, 'a') (1, 'b') ...
    print(i, ch)
```

所以 L06 里 `items[j][1]` 的意思是：第 j 个元组的第 2 个元素（分数）。

---

## 6. 为什么用元组而不是列表

1. **不可变更安全**：函数返回后不会被调用方改坏；
2. **可哈希**：能当字典 key、放进 set；
3. **更轻**：内存和创建开销比列表小；
4. **语义清晰**：`(x, y)` 表示一个坐标/一条记录，不是"一堆可改的东西"。

```python
point = (3, 5)
cache = {point: "学校"}     # 元组可以当 key
```

---

## 7. 小练习

1. 写 `swap(a, b)`，返回交换后的两个值（用元组）。
2. 写 `min_max(nums)`，返回 `(最小值, 最大值)`，调用方解包。
3. 用元组当字典的 key，存三个坐标点和对应的地名。

---

## 8. 一句话总结

**元组 = 不能改的列表 + 可以解包 + 可以当字典 key。**
函数返回多值、`items()`、`enumerate()` 都靠它。
