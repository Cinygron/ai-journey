from datetime import datetime, timedelta

T = int(input())
epoch = datetime(1970, 1, 1)

for _ in range(T):
    parts = input().split()
    t = parts[0] + " " + parts[1]
    x = int(parts[2])
    dt = datetime.strptime(t, "%Y-%m-%d %H:%M:%S")
    total_min = int((dt - epoch).total_seconds() // 60)
    alarm_min = total_min // x * x
    ans = epoch + timedelta(minutes=alarm_min)
    print(ans.strftime("%Y-%m-%d %H:%M:%S"))