"""计算器 v2：支持优先级、括号、负数、小数。

这不是让你背的代码，是让你读懂的代码。
读法：先看 tokenize，再看 Parser 的三个方法（expr / term / factor），
最后看 main 怎么把它们串起来。
"""


def tokenize(s):
    """词法分析：把字符串切成数字和符号。"""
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


class Parser:
    """递归下降解析器：边解析边计算。"""

    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0

    def peek(self):
        """看当前 token，不移动指针。"""
        return self.tokens[self.pos] if self.pos < len(self.tokens) else None

    def advance(self):
        """吃掉当前 token，指针后移。"""
        tok = self.peek()
        self.pos += 1
        return tok

    def parse(self):
        value = self.expr()
        if self.peek() is not None:
            raise ValueError(f"多余的内容: {self.peek()}")
        return value

    # expr := term (('+' | '-') term)*
    def expr(self):
        value = self.term()
        while self.peek() in ("+", "-"):
            op = self.advance()
            rhs = self.term()
            value = value + rhs if op == "+" else value - rhs
        return value

    # term := factor (('*' | '/') factor)*
    def term(self):
        value = self.factor()
        while self.peek() in ("*", "/"):
            op = self.advance()
            rhs = self.factor()
            if op == "*":
                value *= rhs
            else:
                if rhs == 0:
                    raise ZeroDivisionError("除数不能为 0")
                value /= rhs
        return value

    # factor := '-' factor | NUMBER | '(' expr ')'
    def factor(self):
        tok = self.peek()
        if tok == "-":
            self.advance()
            return -self.factor()
        if tok == "(":
            self.advance()
            value = self.expr()
            if self.advance() != ")":
                raise ValueError("括号不匹配")
            return value
        if isinstance(tok, float):
            self.advance()
            return tok
        raise ValueError(f"意外的 token: {tok}")


def calculate(text):
    return Parser(tokenize(text)).parse()


def main():
    print("计算器 v2（支持 + - * /、括号、负数、小数）")
    print("输入 q 退出")
    while True:
        text = input("> ").strip()
        if text == "q":
            print("再见")
            break
        try:
            print("=", calculate(text))
        except ZeroDivisionError as e:
            print("错误:", e)
        except ValueError as e:
            print("错误:", e)


if __name__ == "__main__":
    main()
