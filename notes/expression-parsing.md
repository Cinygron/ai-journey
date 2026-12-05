# 从计算器到表达式解析：知识地图

> 你现在会的是「三段式解析」（`数字 空格 运算符 空格 数字`）。
> 这份笔记讲清楚往上还有哪几层，以及每一层需要什么知识。

---

## 0. 为什么值得学

字符串解析不是只有计算器用：

- 配置文件（`.ini` / `.yaml` / `.toml`）
- JSON / CSV
- 公式引擎（Excel、报表）
- 编译器 / 解释器 / DSL
- 命令行参数、日志解析

**「切分 → 转换 → 分派」**这个套路，是所有解析器的起点。

---

## 1. 四个层次

| 层次 | 支持 | 需要的数据结构 | 难度 |
| --- | --- | --- | --- |
| L0 三段式 | `3 + 4` | 列表 | ★ |
| L1 优先级 | `3 + 4 * 2` | 栈 / 递归 | ★★ |
| L2 括号与负号 | `(3 + 4) * -2` | 栈 / 递归 | ★★★ |
| L3 函数与变量 | `sin(x) + max(1, 2)` | 语法树（AST） | ★★★★ |

---

## 2. L1：先做词法分析（tokenize）

把字符串切成「数字」和「符号」两类 token：

```python
def tokenize(s):
    tokens = []
    i = 0
    while i < len(s):
        ch = s[i]
        if ch.isspace():
            i += 1
        elif ch.isdigit() or ch == '.':
            j = i
            while j < len(s) and (s[j].isdigit() or s[j] == '.'):
                j += 1
            tokens.append(float(s[i:j]))
            i = j
        elif ch in "+-*/()":
            tokens.append(ch)
            i += 1
        else:
            raise ValueError(f"非法字符: {ch}")
    return tokens
```

```python
>>> tokenize("(3+4)*2")
['(', 3.0, '+', 4.0, ')', '*', 2.0]
```

这一步叫**词法分析（lexer）**，是编译器的第一个阶段。

---

## 3. L1 实现一：调度场算法（中缀 → 后缀）

核心：用两个栈，一个放数字（输出），一个放运算符。

```python
def to_rpn(tokens):
    prec = {'+': 1, '-': 1, '*': 2, '/': 2}
    out, ops = [], []

    for t in tokens:
        if isinstance(t, float):
            out.append(t)
        elif t == '(':
            ops.append(t)
        elif t == ')':
            while ops and ops[-1] != '(':
                out.append(ops.pop())
            if not ops:
                raise ValueError("括号不匹配")
            ops.pop()                      # 丢掉 '('
        else:
            while (ops and ops[-1] != '(' and
                   prec[ops[-1]] >= prec[t]):
                out.append(ops.pop())
            ops.append(t)

    while ops:
        if ops[-1] == '(':
            raise ValueError("括号不匹配")
        out.append(ops.pop())
    return out
```

再求后缀表达式（逆波兰式）：

```python
def eval_rpn(rpn):
    st = []
    for t in rpn:
        if isinstance(t, float):
            st.append(t)
        else:
            b = st.pop()
            a = st.pop()
            if t == '+':
                st.append(a + b)
            elif t == '-':
                st.append(a - b)
            elif t == '*':
                st.append(a * b)
            else:
                if b == 0:
                    raise ZeroDivisionError("除数不能为 0")
                st.append(a / b)
    return st[0]
```

测试：

```python
>>> eval_rpn(to_rpn(tokenize("3 + 4 * 2")))
11.0
>>> eval_rpn(to_rpn(tokenize("(3 + 4) * 2")))
14.0
```

---

## 4. L1 实现二：递归下降（更接近真实编译器）

文法：

```
expr   := term (('+' | '-') term)*
term   := factor (('*' | '/') factor)*
factor := NUMBER | '(' expr ')'
```

代码骨架：

```python
class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0

    def peek(self):
        return self.tokens[self.pos] if self.pos < len(self.tokens) else None

    def eat(self, expected):
        tok = self.peek()
        if tok != expected:
            raise ValueError(f"期望 {expected}，得到 {tok}")
        self.pos += 1

    def parse_expr(self):
        value = self.parse_term()
        while self.peek() in ('+', '-'):
            op = self.peek()
            self.pos += 1
            rhs = self.parse_term()
            value = value + rhs if op == '+' else value - rhs
        return value

    def parse_term(self):
        value = self.parse_factor()
        while self.peek() in ('*', '/'):
            op = self.peek()
            self.pos += 1
            rhs = self.parse_factor()
            if op == '*':
                value *= rhs
            else:
                if rhs == 0:
                    raise ZeroDivisionError("除数不能为 0")
                value /= rhs
        return value

    def parse_factor(self):
        tok = self.peek()
        if tok == '(':
            self.pos += 1
            value = self.parse_expr()
            self.eat(')')
            return value
        if isinstance(tok, float):
            self.pos += 1
            return tok
        raise ValueError(f"非法 token: {tok}")
```

调用：

```python
p = Parser(tokenize("(3 + 4) * 2"))
print(p.parse_expr())      # 14.0
```

**递归下降**是大多数真实语言解析器的基础，值得花时间吃透。

---

## 5. L2：负数与括号

- 负号有两种身份：`3 - 4` 是减号，`-3 + 4` 是负号；
- 判断规则：`-` 出现在**开头**或**另一个运算符/左括号之后**，就是负号；
- 在 tokenizer 阶段处理最干净：把它变成 `('neg',)` 或直接并入数字。

---

## 6. L3：语法树（AST）

到函数、变量这一层，就不再边解析边计算，而是先建树：

```python
("+", ("*", 3, 4), ("call", "sin", [2]))
```

然后遍历树求值。好处：

- 可以优化（常量折叠）；
- 可以序列化、重复求值；
- 可以支持变量表、函数表。

Python 自带 `ast` 模块，`ast.parse("1 + 2 * 3", mode="eval")` 能看到真实的语法树。

---

## 7. 练习路线（由易到难）

1. 给现有计算器加**优先级**：`3 + 4 * 2` → 11；
2. 加**括号**：`(3 + 4) * 2` → 14；
3. 加**负数**：`-3 + 5` → 2；
4. 加**连续运算**：`1 + 2 + 3 + 4`；
5. 加**幂运算** `2 ^ 10`（右结合，注意 `2^3^2 = 512`）；
6. 加**变量**：`x = 3`、`x * 2`；
7. 加**函数**：`sqrt(16)`、`max(1, 2, 3)`。

每完成一档，就把输入输出样例写进 README。

---

## 8. 资源

- 《Crafting Interpreters》（免费在线书，从零写解释器）
- 调度场算法（Shunting-yard）维基百科
- Python 官方文档 `ast` 模块
- 编译原理：词法分析 → 语法分析 → 语义分析 → 求值

> 安全提醒：**永远不要用 `eval()` 处理用户输入**。`eval("__import__('os').system('...')")` 可以直接执行命令。自己写解析器才是正路。
