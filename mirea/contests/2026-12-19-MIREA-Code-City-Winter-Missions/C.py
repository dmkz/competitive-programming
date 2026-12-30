# Вердикт: OK, время: 125 мс, память: 10400 КБ
def solve():
    # читаем строку и запоминаем позиции всех красных и синих коробок в отсортированном порядке:
    s = input()
    red, blue = [], []
    for i in range(len(s)):
        if s[i] == 'r': red.append(i)
        else: blue.append(i)
    # теперь мы либо сдвигаем все красные коробки в начало, либо все синие коробки в начало
    # для красных коробок: red[0] -> 0, red[1] -> 1, red[2] -> 2, ..., red[i] -> i
    # ответ: сумма разностей (red[i] - i). Для синих аналогично
    answRed, answBlue = 0, 0
    for i in range(len(red)):
        answRed += red[i] - i
    for i in range(len(blue)):
        answBlue += blue[i] - i
    print(min(answBlue, answRed))
tt = int(input())
for _ in range(tt): solve()