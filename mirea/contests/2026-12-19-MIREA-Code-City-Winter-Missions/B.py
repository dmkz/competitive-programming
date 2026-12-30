# Вердикт: OK, время: 468 мс, память: 28000 КБ
def solve():
    # читаем строку:
    s = list(input())
    # будем поддерживать количество плохих троек и обновлять его после каждого изменения. Нужно обновить
    # только те тройки, в которые входит i-й символ: таких троек не более трёх штук.
    answ = 0
    def check(i):  # функция возвращает True, если тройка s[i:i+3] опасная:
        return 0 <= i and i + 2 < len(s) and ''.join(s[i:i+3]) in ('rbr', 'brb')
    for i in range(len(s)):
        answ += check(i)
    out = [answ]
    # обрабатываем запросы
    q = int(input())
    for _ in range(q):
        i, c = input().split()
        i = int(i) - 1
        # обновляем i-й символ:
        s[i] = c
        # обновляем ответ:
        answ += check(i-2)
        answ += check(i-1)
        answ += check(i)
        out.append(answ)
    print(*out)
tt = int(input())
for _ in range(tt): solve()