# Вердикт: OK, время: 109 мс, память: 3500 КБ
def solve():
    # ответ равен результату деления (r+b)/k, округлённому вверх. Используем целочисленное деление
    r, b, k = map(int, input().split())
    print((r + b + k - 1) // k)
tt = int(input())
for _ in range(tt): solve()