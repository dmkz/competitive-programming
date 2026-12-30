// Вердикт: OK, время: 140 мс, память: 0 КБ
#include <bits/stdc++.h>
using namespace std;
void solve() {
    // читаем входные данные:
    int n, q;
    cin >> n >> q;
    vector<int64_t> t(n);
    for (auto &it : t) cin >> it;
    // все t[i] должны быть членами одной арифметической прогрессии: t[i] = start + k[i] * d
    // нужно посчитать количество различных d. Максимальное возможное d - наибольший общий делитель
    // разностей соседних элементов, вычитая, start сокращается, получается:
    // t[i+1] - t[i] = (k[i+1] - k[i]) * d. Все подходящие d делятся на НОД разностей => делители.
    // нужно найти НОД(t[i+1]-t[i]), получить список всех его делителей, и дальше бинарным поиском
    // в отсортированном массиве делителей считать ответ - количество чисел на отрезке [L, R].
    // вычисляем НОД:
    int64_t g = 0;
    for (int i = 1; i < n; i++)
        g = gcd(g, t[i] - t[i-1]);
    // ищем его делители:
    vector<int64_t> divs;
    for (int64_t x = 1; x * x <= g; x++)
        if (g % x == 0) {
            divs.push_back(x);
            divs.push_back(g / x);
        }
    // сортируем и удаляем повторы:
    sort(divs.begin(), divs.end());
    divs.erase(unique(divs.begin(), divs.end()), divs.end());
    // отвечаем на запросы бинарным поиском в отсортированном массиве:
    while (q --> 0) {
        int64_t l, r; cin >> l >> r;
        auto rIter = upper_bound(divs.begin(), divs.end(), r);
        auto lIter = lower_bound(divs.begin(), divs.end(), l);
        cout << rIter - lIter << '\n';
    }
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt = 1; //cin >> tt;
    while (tt --> 0) solve();
    return 0;
}
