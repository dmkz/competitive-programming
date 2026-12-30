// Вердикт: OK, время: 46 мс, память: 0 КБ
#include <bits/stdc++.h>
using namespace std;
void solve() {
    // читаем строку и запоминаем позиции всех красных и синих коробок в отсортированном порядке:
    string s; cin >> s;
    vector<int> red, blue;
    for (int i = 0; i < (int)s.size(); i++)
        if (s[i] == 'r') red.push_back(i);
        else blue.push_back(i);
    // теперь мы либо сдвигаем все красные коробки в начало, либо все синие коробки в начало
    // для красных коробок: red[0] -> 0, red[1] -> 1, red[2] -> 2, ..., red[i] -> i
    // ответ: сумма разностей (red[i] - i). Для синих аналогично
    int64_t answRed{}, answBlue{};
    for (int i = 0; i < (int)red.size(); i++)
        answRed += red[i] - i;
    for (int i = 0; i < (int)blue.size(); i++)
        answBlue += blue[i] - i;
    cout << min(answBlue, answRed) << '\n';
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt; cin >> tt;
    while (tt --> 0) solve();
    return 0;
}
