scores = {"张三": 85, "李四": 92, "王五": 78}
total = 0
for name in scores:
    total += scores[name]
print(f"平均分：{total / len(scores):.2f}")
top = scores["张三"]                  
for name in scores:
    if scores[name] > top:
        top = scores[name]           

items = list(scores.items()) 
for i in range(len(items)):
    best = i                         
    for j in range(i + 1, len(items)):
        if items[j][1] > items[best][1]:   
            best = j                 
    items[i], items[best] = items[best], items[i]   

# 最高分：并列时全输出，不带分数
top_names = [name for name in scores if scores[name] == top]
print("最高分：" + "、".join(top_names))

# 打印：用中文冒号
for name, score in items:
    print(f"{name}：{score}")