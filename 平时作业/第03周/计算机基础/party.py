"""晚会按报名顺序排节目。输入如 19:00 换成分钟数，支持跨午夜。"""
def schedule(start, items, gap=2):
    hour, minute = map(int, start.split(':'))
    if not (0 <= hour < 24 and 0 <= minute < 60 and gap >= 0):
        raise ValueError("时间无效")
    t = hour * 60 + minute
    def clock(value):
        day, rest = divmod(value, 1440)
        h, m = divmod(rest, 60)
        return (f"+{day}天 " if day else "") + f"{h:02}:{m:02}"
    for name, duration in items:
        if duration <= 0:
            raise ValueError("节目时长需为正数")
        print(clock(t), "-", clock(t + duration), name)
        t += duration + gap

if __name__ == "__main__":
    schedule("19:00", [("开场合唱", 5), ("魔术", 8), ("校园短剧", 15), ("合影", 5)])
