# Вердикт: OK, время: 156 мс, память: 4300 КБ
def ask(x):
    x %= n
    print("?", x, flush=True)
    result = int(input())
    return result
def answer(x, y):
    x %= n
    y %= n
    if x > y: x, y = y, x
    print("!", x, y, flush=True)
def solve():
    global n
    n = int(input())
    d0 = ask(0)
    if d0 == 0:
        d1 = ask(n//2)
        if d1 == 0:
            # 2 запроса
            answer(0, n//2)
            return
        if ask(n//2-d1) == 0:
            # 3 запроса
            answer(0, n//2-d1)
            return
        answer(0,n//2+d1)
        return
    d1 = ask(d0)
    if d1 == 0:
        # одно из сокровищ точно в +d0
        # второе лежит на отрезке (d0, n-d0]
        len = n-2*d0  # чётное число
        half = len // 2
        mid = n-d0-half
        d2 = ask(mid)
        if d2 == 0:
            answer(d0, mid)
            return
        # очень аккуратно нужно с серединой - может указать на уже найденную точку:
        if mid-d2 == d0:
            answer(d0, mid+d2)
            return
        if ask(mid-d2) == 0:
            answer(d0, mid-d2)
            return
        answer(d0,mid+d2)
    else:
        # одно из сокровищ точно в -d0
        # второе лежит на отрезке (d0, n-d0)
        half = (n-2*d0)//2
        mid = d0 + half
        d2 = ask(mid)
        if d2 == 0:
            answer(mid, -d0)
            return
        if ask(mid-d2) == 0:
            answer(mid-d2, -d0)
            return
        answer(mid+d2,-d0)
tt = int(input())
for _ in range(tt): solve()