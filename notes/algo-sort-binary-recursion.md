# 排序、二分、递归：深层理解

> 这三个不是三招孤立技巧，而是一条链：
> **排序制造单调性 → 二分利用单调性 → 递归/分治实现排序与二分。**

---

## 一、排序

### 1. 为什么排序重要

排序把「无序」变成「有序」，之后才能：

- 二分查找；
- 双指针、贪心；
- 去重、找中位数、找第 k 大；
- 数据预处理（AI 里的数据集排序、按长度分桶）。

### 2. 比较排序的下界

任何**基于比较**的排序，最坏情况至少要做 **Ω(n log n)** 次比较。

直觉：n 个元素有 n! 种排列，每次比较只能区分两种情况，决策树高度至少 log₂(n!) ≈ n log n。

所以归并、快排、堆排都已经「接近最优」，冒泡/插入/选择 O(n²) 只在教学和小数据里有意义。

### 3. 常见排序对比

| 算法 | 平均 | 最坏 | 空间 | 稳定 | 特点 |
| --- | --- | --- | --- | --- | --- |
| 冒泡 | O(n²) | O(n²) | O(1) | ✅ | 教学用 |
| 插入 | O(n²) | O(n²) | O(1) | ✅ | 近乎有序时接近 O(n) |
| 选择 | O(n²) | O(n²) | O(1) | ❌ | 交换次数少 |
| 归并 | O(n log n) | O(n log n) | O(n) | ✅ | 稳定，分治 |
| 快排 | O(n log n) | O(n²) | O(log n) | ❌ | 实际最快，需随机化 |
| 堆排 | O(n log n) | O(n log n) | O(1) | ❌ | 原地，适合求 top-k |
| Timsort | O(n log n) | O(n log n) | O(n) | ✅ | Python 内置 |

### 4. 稳定性

稳定 = 相等元素的相对顺序不变。

有什么用？**多键排序**：

```python
# 先按分数排，分数相同按名字排
students.sort(key=lambda s: s["name"])
students.sort(key=lambda s: s["score"], reverse=True)
```

第二趟排序是稳定的，所以同分的人保留了第一趟的名字顺序。

### 5. Python 的排序

```python
nums.sort()                         # 原地
sorted(nums)                        # 新列表
sorted(nums, reverse=True)          # 降序
sorted(words, key=len)              # 按长度
sorted(items, key=lambda x: (-x[1], x[0]))  # 次数降序 + 字母升序
```

Timsort：归并 + 插入的混合，利用了数据中已有序的片段，实际非常快。

---

## 二、二分

### 1. 本质不是「数组查找」

二分的本质是：**在一个单调的判定上，找边界。**

只要满足「某个条件在左半部分为假、右半部分为真」，就能二分，不一定是数组。

### 2. 两种模板

**模板 A：闭区间查找**

```python
def binary_search(arr, target):
    left, right = 0, len(arr) - 1
    while left <= right:
        mid = (left + right) // 2
        if arr[mid] == target:
            return mid
        elif arr[mid] < target:
            left = mid + 1
        else:
            right = mid - 1
    return -1
```

**模板 B：左闭右开找边界（lower_bound）**

```python
def lower_bound(arr, target):
    left, right = 0, len(arr)
    while left < right:
        mid = (left + right) // 2
        if arr[mid] < target:
            left = mid + 1
        else:
            right = mid
    return left        # 第一个 >= target 的位置
```

- `lower_bound`：第一个 `>= x`
- `upper_bound`：第一个 `> x`
- 两者相减 = x 出现的次数

### 3. 为什么容易死循环

错误写法：

```python
while left < right:
    mid = (left + right) // 2
    if ...:
        left = mid        # ❌ left 不动，死循环
```

规则：

- 区间是 `[left, right]` → `left = mid + 1`、`right = mid - 1`、循环用 `<=`；
- 区间是 `[left, right)` → `left = mid + 1`、`right = mid`、循环用 `<`。

两套模板别混用。

### 4. 二分答案（蓝桥杯高频）

当问题是「最小化最大值」或「最大化最小值」，且答案有单调性：

```python
def can(x):
    # 判断答案 x 是否可行，必须单调（x 可行 -> 更大的 x 也可行）
    ...

left, right = 答案下界, 答案上界
while left < right:
    mid = (left + right) // 2
    if can(mid):
        right = mid
    else:
        left = mid + 1
print(left)
```

经典题：分巧克力、跳石头、砍树、包裹快递。

### 5. 复杂度

每次砍一半，O(log n)。100 万个数最多 20 次，10 亿最多 30 次。

---

## 三、递归

### 1. 本质：函数调用栈

```python
def fact(n):
    if n == 0:
        return 1
    return n * fact(n - 1)
```

`fact(3)` 的执行：

```
fact(3) → 3 * fact(2)
              fact(2) → 2 * fact(1)
                            fact(1) → 1 * fact(0)
                                          fact(0) → 1
```

每层调用压栈，返回时弹栈。

### 2. 三要素

1. **终止条件**：最小子问题的答案；
2. **递推关系**：大问题怎么用小问题表示；
3. **收敛**：每次调用参数必须更接近终止条件。

缺一个就会栈溢出或返回 None。

### 3. 递归树与复杂度

```python
def fib(n):
    if n < 2:
        return n
    return fib(n - 1) + fib(n - 2)
```

递归树有大量重复节点，复杂度 O(2ⁿ)。

记忆化后每个子问题只算一次，O(n)——**递归的复杂度看「不同子问题的个数 × 每个子问题的代价」**。

### 4. 递归 vs 迭代

- 递归：代码短、贴合定义；有栈开销，Python 默认递归深度约 1000；
- 迭代：无栈溢出、通常更快；代码可能啰嗦。

```python
import sys
sys.setrecursionlimit(10000)   # 万不得已才用
```

### 5. 分治：递归的高级形态

```
分：把问题拆成子问题
治：递归解决子问题
合：合并结果
```

- 归并排序：分成两半 → 各自排序 → 合并；
- 快排：选基准 → 分区 → 递归两边；
- 二分：砍一半，只在一边递归。

### 6. 回溯：递归 + 撤销

```python
def dfs(path, used):
    if len(path) == n:
        print(path)
        return
    for x in range(1, n + 1):
        if x not in used:
            used.add(x)
            path.append(x)
            dfs(path, used)
            path.pop()        # 撤销
            used.remove(x)
```

全排列、N 皇后、迷宫，都是这个套路。

---

## 四、三者的联系

```
排序 ──制造单调性──> 二分
  │                    │
  └──分治/递归实现──────┘
```

- 二分要求有序 → 先排序；
- 归并/快排本身就是递归/分治；
- 二分也可以用递归写：

```python
def bs(arr, target, left, right):
    if left > right:
        return -1
    mid = (left + right) // 2
    if arr[mid] == target:
        return mid
    if arr[mid] < target:
        return bs(arr, target, mid + 1, right)
    return bs(arr, target, left, mid - 1)
```

---

## 五、蓝桥杯怎么考

| 题型 | 用到 |
| --- | --- |
| 排序后输出 / 去重 | 排序 |
| 找第 k 大 / 中位数 | 排序 |
| 在有序数组中查找 | 二分 |
| 最小化最大值（分巧克力、跳石头） | 二分答案 |
| 全排列、组合、迷宫 | 递归/回溯 |
| 归并排序求逆序对 | 分治 |

---

## 六、练习清单

1. 手写冒泡、插入、归并排序，比较 1 万条数据的耗时；
2. 用 `lower_bound` 统计 `[1,2,2,2,3]` 中 2 的个数；
3. 二分答案：把 10 块巧克力分给 5 个人，每人正方形且一样大，求最大边长；
4. 递归求阶乘、斐波那契（记忆化）；
5. 回溯输出 1~3 的全排列。

---

## 七、一句话总结

- **排序**：把无序变有序，代价 O(n log n)，换来后续 O(log n) 的可能；
- **二分**：在单调性上砍一半，核心是「判定函数 + 边界」；
- **递归**：把大问题交给同类的子问题，核心是「终止 + 递推 + 收敛」。
