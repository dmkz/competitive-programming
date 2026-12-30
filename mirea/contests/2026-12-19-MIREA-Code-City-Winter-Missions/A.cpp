// Вердикт: OK, время: 31 мс, память: 0 КБ
#include <bits/stdc++.h>
using namespace std;
void solve() {
    // ответ равен результату деления (r+b)/k, округлённому вверх. Используем целочисленное деление
    int r, b, k; cin >> r >> b >> k;
    cout << (r + b + k - 1) / k << '\n';
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt; cin >> tt;
    while (tt --> 0) solve();
    return 0;
}