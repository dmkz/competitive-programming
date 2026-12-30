// Вердикт: OK, время: 93 мс, память: 0 КБ
#include <bits/stdc++.h>
using namespace std;
void solve() {
    // читаем строку:
    string s; cin >> s;
    // будем поддерживать количество плохих троек и обновлять его после каждого изменения. Нужно обновить
    // только те тройки, в которые входит i-й символ: таких троек не более трёх штук.
    int answ = 0;
    auto check = [&](int i) { // функция возвращает true, если тройка s(i, i+1, i+2) опасная:
        return i >= 0 && i + 2 < (int)s.size() && (s.substr(i, 3) == "rbr" || s.substr(i, 3) == "brb");
    };
    for (int i = 0; i < (int)s.size(); i++)
        answ += check(i);
    cout << answ;
    // обрабатываем запросы
    int q; cin >> q;
    while (q --> 0) {
        int i; char c; cin >> i >> c;
        i--;
        // обновляем i-й символ:
        s[i] = c;
        // обновляем ответ:
        answ += check(i-2);
        answ += check(i-1);
        answ += check(i);
        cout << ' ' << answ;
    }
    cout << '\n';
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt; cin >> tt;
    while (tt --> 0) solve();
    return 0;
}
