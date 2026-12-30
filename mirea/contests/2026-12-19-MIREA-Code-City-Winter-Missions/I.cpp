// Вердикт: OK, время: 359 мс, память: 65900 КБ
#include <bits/stdc++.h>
#define all(x) (x).begin(),(x).end()
using namespace std;
using pii = pair<int,int>;
void solve() {
    // читаем дерево, строим списки смежности, сортируем потомков:
    int n, k; cin >> n >> k;
    vector adj(1+n, vector<pii>{});
    for (int i = 0; i < n-1; i++) {
        int u, v, w; cin >> u >> v >> w;
        w %= k;
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }
    for (int u = 1; u <= n; u++)
        sort(all(adj[u]));
    // запускаем обход в глубину, получая все ответы:
    vector<int> cnt(k);
    function<void(int,int)> dfs = [&](int u, int p) {
        // активируем саму вершину u:
        cout << (++cnt[0]) << '\n';
        for (const auto &[v, w] : adj[u]) if (v != p) {
            // при спуске в поддерево v все расстояния увеличиваются на w
            // для остатков это означает циклический сдвиг на w:
            auto saved = cnt;
            rotate(cnt.begin(), cnt.begin()+w, cnt.end());
            auto before = cnt;
            // делаем рекурсивный спуск:
            dfs(v, u);
            // откатываем изменения, оставляя поддерево
            // сначала получаем вклад поддерева v:
            for (int d = 0; d < k; d++) cnt[d] -= before[d];
            // сдвигаем его на w, так как путь до каждой вершины поддерева увеличился на w при возврате:
            rotate(cnt.begin(), cnt.begin()+w, cnt.end());
            // возвращаем вклад остальных вершин - тех, которые были до спуска в поддерево v:
            for (int d = 0; d < k; d++) cnt[d] += saved[d];
        }
    };
    dfs(1, 0);
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt = 1; // cin >> tt;
    while (tt --> 0) solve();
    return 0;
}
