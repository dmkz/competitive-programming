// Вердикт: OK, время: 296 мс, память: 83900 КБ
#include <bits/stdc++.h>
#define int ll
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pii = pair<int,int>;
const ll inf = (ll)4e18L;
void setmax(auto &x, const auto &y) { if (x < y) x = y; }
int uppos(const auto &vec, const auto &x) { return int(upper_bound(all(vec), x) - vec.begin()); }
int lowpos(const auto &vec, const auto &x) { return int(lower_bound(all(vec), x) - vec.begin()); }
// структура данных Sparse Table позволяет добавлять элементы в конец за O(log(n)) и находить максимум на отрезке [L, R] за O(1)
// для этого мы предподсчитываем таблицу data[i][2^p] = максимум на отрезке длины, равной степени двойки, заканчивающейся в i
template<int PMAX = 20>
struct SparseTable {
    vector<vector<int>> data;
    vector<int> poses;
    // добавление (pos, x) в конец:
    void push_back(int pos, int x) {
        const int i = (int)data.size();
        data.push_back(vector<int>(PMAX, x));
        poses.push_back(pos);
        // предподсчёт максимумов для каждого отрезка, длина которого равна степени двойки и заканчивается в i:
        for (int p = 1; p < PMAX; p++)
            if (i-(1<<(p-1)) >= 0)
                data[i][p] = max(data[i][p-1], data[i-(1<<(p-1))][p-1]);
    }
    // запрос максимума на отрезке от l до r:
    int getMax(int l, int r) const {
        // так как мы храним элементы в сжатом виде (только нужные), то сначала бинпоиском находим границы отрезка:
        int li = lowpos(poses, l), ri = uppos(poses, r)-1;
        if (li > ri) return -inf;
        // затем уже делаем запрос на этом отрезке:
        int len = ri - li + 1;
        int pw = __lg(len);
        return max(data[ri][pw], data[li+(1<<pw)-1][pw]);
    }
};
void solve() {
    // читаем входные данные:
    int n, l, r, k;
    cin >> n >> l >> r >> k;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    // считаем префсуммы:
    vector<ll> s(1+n, 0);
    for (int i = 0; i < n; i++)
        s[i+1] = s[i] + a[i];
    // сумма на отрезке делится на k => (s[r] - s[l-1]) % k == 0 => s[r] == s[l-1] (mod k)
    // считаем динамику и храним значения в любой структуре данных, которая позволяет добавлять
    // новые значения в конец и считать максимум на любом отрезке быстро. Sparse Table подходит
    // храним отдельную структуру для каждого остатка от деления k, чтобы выбирать максимум только
    // среди удовлетворяющих условиям на сумму вариантов:
    vector dp(k, SparseTable());
    dp[0].push_back(0, 0);
    ll answ = 0;
    for (int i = 1; i <= n; i++) {
        // не берём ни один элемент: подходит лучший ответ среди рассмотренных
        ll curr = answ;
        // берём хотя бы один элемент:
        const int remI = s[i] % k;
        // l <= i-j => j <= i - l
        // i-j <= r => j >= i - r
        setmax(curr, i + dp[remI].getMax(i-r, i-l));
        dp[remI].push_back(i, curr-i);
        answ = curr;
    }
    cout << answ << '\n';
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt = 1; cin >> tt;
    while (tt --> 0) solve();
    return 0;
}