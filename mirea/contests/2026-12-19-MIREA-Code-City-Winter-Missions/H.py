# Вердикт: OK, время: 921 мс, память: 107200 КБ
from bisect import bisect_left, bisect_right
inf = 4 * 10**18
# структура данных Sparse Table позволяет добавлять элементы в конец за O(log(n)) и находить максимум на отрезке [L, R] за O(1)
# для этого мы предподсчитываем таблицу data[i][2^p] = максимум на отрезке длины, равной степени двойки, заканчивающейся в i
class SparseTable:
    __slots__ = ("data", "poses")
    def __init__(self):
        self.data, self.poses = [], []
    # добавление (pos, x) в конец:
    def push_back(self, pos, x):
        data = self.data
        i = len(data)
        row = [x]
        data.append(row)
        self.poses.append(pos)
        # предподсчёт максимумов для каждого отрезка, длина которого равна степени двойки и заканчивается в i:
        for p in range(1, (i+1).bit_length()):
            y = data[i-(1<<(p-1))][p-1]
            if x < y: x = y
            row.append(x)
    # запрос максимума на отрезке от l до r:
    def getMax(self, l, r):
        # так как мы храним элементы в сжатом виде (только нужные), то сначала бинпоиском находим границы отрезка:
        li, ri = bisect_left(self.poses, l), bisect_right(self.poses, r)-1
        if li > ri: return -inf
        # затем уже делаем запрос на этом отрезке:
        len = ri - li + 1
        pw = len.bit_length() - 1
        return max(self.data[ri][pw], self.data[li+(1<<pw)-1][pw])
def solve():
    # читаем входные данные:
    n, l, r, k = map(int, input().split())
    a = list(map(int, input().split()))
    # считаем префсуммы:
    s = [0] * (n+1)
    for i in range(n):
        s[i+1] = s[i] + a[i]
    # сумма на отрезке делится на k => (s[r] - s[l-1]) % k == 0 => s[r] == s[l-1] (mod k)
    # считаем динамику и храним значения в любой структуре данных, которая позволяет добавлять
    # новые значения в конец и считать максимум на любом отрезке быстро. Sparse Table подходит
    # храним отдельную структуру для каждого остатка от деления k, чтобы выбирать максимум только
    # среди удовлетворяющих условиям на сумму вариантов:
    dp = [None] * k
    dp[0] = SparseTable()
    dp[0].push_back(0, 0)
    answ = 0
    for i in range(1, n+1):
        # не берём ни один элемент: подходит лучший ответ среди рассмотренных
        curr = answ
        # берём хотя бы один элемент:
        remI = s[i] % k
        # l <= i-j => j <= i - l
        # i-j <= r => j >= i - r
        if dp[remI] is None: dp[remI] = SparseTable()
        else: curr = max(curr, i + dp[remI].getMax(i-r, i-l))
        dp[remI].push_back(i, curr-i)
        answ = curr
    print(answ)
tt = int(input())
for _ in range(tt): solve()