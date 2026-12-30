# Вердикт: OK, время: 890 мс, память: 100100 КБ
from collections import deque
inf = 10**9 + 7
def solve():
    # читаем данные
    nRows, nCols = map(int, input().split())
    a = [list('#' * (nCols + 2))]
    for _ in range(nRows): a.append(list('#' + ''.join(input().split()) + '#'))
    a.append(list('#' * (nCols + 2)))
    # находим старт
    startRow, startCol = -1, -1
    for r in range(1, nRows + 1):
        for c in range(1, nCols + 1):
            if a[r][c] == 'S':
                startRow, startCol = r, c
                a[r][c] = '.'
    # находим преследователей
    enemies = []
    for r in range(1, nRows + 1):
        for c in range(1, nCols + 1):
            if a[r][c] == 'X':
                enemies.append((r, c)); a[r][c] = '.'
    # находим расстояния от старта до всех убежищ:
    distS = [[inf] * (nCols + 2) for _ in range(nRows + 2)]
    que = deque()
    que.append((startRow, startCol))
    distS[startRow][startCol] = 0
    moves = ((0, -1), (-1, 0), (0, +1), (+1, 0))
    while que:
        r, c = que.popleft()
        if a[r][c] == 'T': continue
        nd = distS[r][c] + 1
        for dr, dc in moves:
            nr, nc = r + dr, c + dc
            if a[nr][nc] != '#' and distS[nr][nc] == inf:
                distS[nr][nc] = nd
                que.append((nr, nc))
    # находим расстояния от преследователей до всех убежищ:
    distF = [[inf] * (nCols + 2) for _ in range(nRows + 2)]
    for r, c in enemies:
        que.append((r, c)); distF[r][c] = 0
    while que:
        r, c = que.popleft()
        nd = distF[r][c] + 1
        for dr, dc in moves:
            nr, nc = r + dr, c + dc
            if a[nr][nc] != '#' and distF[nr][nc] == inf:
                distF[nr][nc] = nd
                que.append((nr, nc))
    # считаем ответ:
    answ = 0
    for r in range(1, nRows + 1):
        for c in range(1, nCols + 1):
            if a[r][c] == 'T' and distS[r][c] < distF[r][c]:
                answ += 1
    print(answ)
tt = int(input())
for _ in range(tt): solve()