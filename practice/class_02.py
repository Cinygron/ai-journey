class Student:
    def __init__(self, name, scores):
        self.name = name
        self.scores = scores          # 列表属性

    def add_score(self, score):
        self.scores.append(score)

    def average(self):
        return sum(self.scores) / len(self.scores)
s = Student("李四", [80, 90, 70])
s.add_score(100)
print(s.average())     # 85.0
print(s.scores)        # [80, 90, 70, 100]