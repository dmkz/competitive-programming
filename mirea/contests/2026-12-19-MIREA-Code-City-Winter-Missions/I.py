# Вердикт: OK, время: 1296 мс, память: 144300 КБ
def solve():
    # читаем дерево, строим списки смежности, сортируем потомков:
    n, k = map(int, input().split())
    adj = [[] for _ in range(1+n)]
    for i in range(n-1):
        u, v, w = map(int, input().split())
        w %= k
        adj[u].append((v, w))
        adj[v].append((u, w))
    for u in range(1, n+1):
        adj[u].sort(reverse=True)
    # запускаем обход в глубину, получая все ответы:
    # используем собственный стек, так как без него на PyPy3-64 получаем
    # RE9 даже с setrecursionlimit(n+100), а на обычном Python 3 получаем TLE 10
    # (u, p, w) - спуск в вершину u из вершины p по ребру веса w
    # (0, w, saved, before) - возврат из поддерева по ребру веса w
    cnt = [0] * k
    stack = [(1, 0, 0)]
    while stack:
        item = stack.pop()
        if item[0]:
            u, p, w = item
            # при спуске в поддерево все расстояния увеличиваются на w
            # для остатков это означает циклический сдвиг на w:
            if w:
                saved = cnt
                cnt = cnt[w:] + cnt[:w]
                before = cnt.copy()
                stack.append((0, w, saved, before))
            # активируем саму вершину u:
            cnt[0] += 1
            print(cnt[0])
            # добавляем потомков в стек в обратном порядке, чтобы
            # посещать их в порядке возрастания номеров:
            for v, w in adj[u]:
                if v != p: stack.append((v, u, w))
        else:
            w, saved, before = item[1:]
            # откатываем изменения, оставляя поддерево
            # сначала получаем вклад поддерева:
            for d in range(k): cnt[d] -= before[d]
            # сдвигаем его на w, так как путь до каждой вершины поддерева увеличился на w при возврате:
            cnt = cnt[w:] + cnt[:w]
            # возвращаем вклад остальных вершин - тех, которые были до спуска в поддерево:
            for d in range(k): cnt[d] += saved[d]
solve()