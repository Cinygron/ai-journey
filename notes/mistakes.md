# 错题本：我写 Python 踩过的坑

> 来源：2026-11-25 ～ 12-04 的所有练习代码（hello.py、primes.py、fib.py、practice/p01–p12）。
> 用法：每次提交前，对着最后一节的「自检清单」过一遍。

---

## 一、命名：不要覆盖内置

| 错误写法 | 后果 |
| --- | --- |
| `def print(n): ...` | 覆盖内置 `print`，之后 `print(print(7))` 什么都不输出 |
| `sum = 0` | 覆盖内置 `sum`；函数里再 `sum += i` 会 `UnboundLocalError` |
| `global sum` | 没必要，用局部变量 |
| 函数全叫 `is_palindrome` | p07 字符串统计、p11 排序、p12 去重都用了这个名字，纯复制残留 |

**规则**：`print / input / sum / max / min / list / dict / set / str / sorted` 都不能当变量名或函数名。

---

## 二、大小写与拼写

| 错误 | 正确 | 说明 |
| --- | --- | --- |
| `false` | `False` | Python 大小写敏感 |
| `double(...)` | `float(...)` | 没有 `double` 这个内置函数 |
| `null` | `None` | 空值叫 `None` |
| `qppend` | `append` | 拼写错误 |
| `retturn` | `return` | 拼写错误 |

**注意**：拼错不一定是语法错误，只有执行到那一行才会 `NameError`——所以「能运行」不等于「写对了」。

---

## 三、控制流（最容易错的一类）

### 1. `return` 写在循环里 → 提前结束整个函数

```python
# 错：只算到 i=1 就返回
for i in range(1, n + 1):
    total += i
    return total

# 对：循环结束后再返回
for i in range(1, n + 1):
    total += i
return total
```

### 2. 前置条件判断写在循环里 → 循环不执行时永远不触发

```python
# 错：n<0 时循环一次都不进，判断永远不执行
for i in range(1, n + 1):
    if n < 0:
        return "负数没有阶乘"

# 对：判断放函数开头
if n < 0:
    return "负数没有阶乘"
for i in range(1, n + 1):
    ...
```

### 3. 函数定义了 ≠ 调用了

```python
def top(n):
    ...

# 少了这一行，程序什么都不做，退出码 0，不报错
top(n)
```

**教训**：p09–p12 全都「静默成功」，就是因为函数定义了没调用。

### 4. `for j in 7:` 不合法

整数不能迭代，要 `range(7)`。报错：`TypeError: 'int' object is not iterable`。

### 5. `input()` 写在循环外 → 只能输入一次

```python
# 错
i = int(input(...))
for j in range(7):
    if i > n: ...
    # 永远比较同一个数

# 对
for j in range(7):
    i = int(input(...))
```

### 6. 分支顺序错误

```python
if i > n:
    print("大了")
elif i < n:
    print("小了")
elif j == 7:          # 猜对时也满足 j==7，会先打印"机会用完了"
    print("机会用完了")
else:
    print("猜对了")
```

---

## 四、列表与下标（第二高发）

### 1. 列表里放的是「一个元素」还是「多个字符」

```python
word = "hello"
arr = [word]       # ["hello"]，长度 1
arr = list(word)   # ['h','e','l','l','o']，长度 5
```

### 2. 循环里重复创建列表 → 只剩最后一个

```python
# 错
for i in range(1, n + 1):
    arr = [int(input())]   # 每轮重置，最后只剩一个数

# 对：先创建，再 append
arr = []
for i in range(1, n + 1):
    arr.append(int(input()))
```

### 3. 把「元素的值」当「下标」用

```python
for i in arr:
    arr[i]        # 错：i 是值，不是下标

for i in range(len(arr)):
    arr[i]        # 对：i 是下标
```

### 4. 空列表取下标

```python
arr = []
arr[0]            # IndexError: list index out of range
```

### 5. 边遍历边 remove

```python
for i in range(len(arr)):
    if arr[i] == None:
        arr.remove(arr[i])   # 删完后下标错位
```

---

## 五、算法逻辑

### 1. 加权统计 ≠ 分类计数（p07）

错误思路：字母 +5、数字 +3、空格 +1、其他 +1，求和。
题目要求：四个独立计数器，各 +1。

### 2. 斐波那契

```python
# 错：先加后打印，缺 0，多两项
l = t + n
print(l)
t, n = n, l

# 对：先打印 t，再更新
print(t, end=" ")
t, n = n, t + n
```

递归基准：

```python
# 错：n=1 会走 else，递归到 -1
if n < 1:
    return n

# 对
if n < 2:
    return n
```

### 3. 冒泡排序交换写错（p11）

```python
# 错：赋值顺序乱，没有真正交换
n = arr[i]
arr[i] = n
arr[j] = arr[i]

# 对
arr[j], arr[j + 1] = arr[j + 1], arr[j]
```

### 4. 记忆化

```python
memo = {}
def fib(n):
    if n < 2:
        return n
    if n in memo:          # 先查缓存
        return memo[n]
    memo[n] = fib(n - 1) + fib(n - 2)   # 算完再存
    return memo[n]
```

---

## 六、工程习惯

1. **写完不运行就交**：p02 的 `sum += i` 在函数里根本没跑过。
2. **文件存到 `__pycache__`**：那是 Python 自动生成的缓存目录，且被 `.gitignore` 忽略。
3. **粘贴片段覆盖整个文件**：p07 丢了 `input` 和 `print`，p08 丢了两个函数定义。
4. **文件名和题目不符**：`fit.py`、`p07_leap.py`…全部叫 leap。
5. **不保存就运行**：改了代码但没按 `Ctrl+S`。
6. **不 commit 就继续**：12 道题攒到最后才提交。

**规则**：改完 → `Ctrl+S` → 运行 → 看输出 → 对了再写下一题。

---

## 七、提交前自检清单

1. 程序真的运行过了吗？输出和预期一致吗？
2. 每个 `def` 都在后面被调用了吗？
3. 变量/函数名有没有撞上内置名？
4. 循环里的 `return` 是故意的吗？
5. `input()` 在循环里吗？需要重复输入吗？
6. 这个 `i` 是下标还是元素值？
7. 空列表、0、负数、边界值测过吗？
8. 文件保存在 `practice/` 吗？`git status` 看过吗？

---

## 八、读报错的方法

```
Traceback (most recent call last):
  File "p08.py", line 1, in <module>
    c = double(input(...))
        ^^^^^^
NameError: name 'double' is not defined
```

- 先看**最后一行**：错误类型 + 描述；
- 再看 `File "...", line N`：出错位置；
- `NameError` = 名字没定义；`TypeError` = 类型用错；`IndexError` = 下标越界；`UnboundLocalError` = 局部变量没赋值就使用。
