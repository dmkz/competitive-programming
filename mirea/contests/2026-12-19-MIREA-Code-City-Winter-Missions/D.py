from bisect import bisect_left, bisect_right
# Вердикт: OK, время: 640 мс, память: 29000 КБ
from math import gcd, isqrt
def solve():
    # читаем входные данные:
    n, q = map(int, input().split())
    t = list(map(int, input().split()))
    # все t[i] должны быть членами одной арифметической прогрессии: t[i] = start + k[i] * d
    # нужно посчитать количество различных d. Максимальное возможное d - наибольший общий делитель
    # разностей соседних элементов, вычитая, start сокращается, получается:
    # t[i+1] - t[i] = (k[i+1] - k[i]) * d. Все подходящие d делятся на НОД разностей => делители.
    # нужно найти НОД(t[i+1]-t[i]), получить список всех его делителей, и дальше бинарным поиском
    # в отсортированном массиве делителей считать ответ - количество чисел на отрезке [L, R].
    # вычисляем НОД:
    g = 0
    for i in range(1, n):
        g = gcd(g, t[i] - t[i-1])
    # ищем его делители:
    divs = []
    for x in range(1, isqrt(g) + 1):
        if g % x == 0:
            divs.append(x)
            divs.append(g // x)
    # сортируем и удаляем повторы:
    divs = sorted(set(divs))
    # отвечаем на запросы бинарным поиском в отсортированном массиве:
    for _ in range(q):
        l, r = map(int, input().split())
        rIter = bisect_right(divs, r)
        lIter = bisect_left(divs, l)
        print(rIter - lIter)
solve()