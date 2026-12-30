// Вердикт: OK, время: 156 мс, память: 12400 КБ
#include <bits/stdc++.h>
using namespace std;
const int inf = (int)1e9+7;
void solve() {
    // читаем данные
    int nRows, nCols; cin >> nRows >> nCols;
    vector<string> a(nRows);
    for (auto &it : a) cin >> it;
    // находим старт
    int startRow = -1, startCol = -1;
    for (int r = 0; r < nRows; r++)
        for (int c = 0; c < nCols; c++)
            if (a[r][c] == 'S') {
                startRow = r, startCol = c;
                a[r][c] = '.';
            }
    // находим преследователей
    vector<pair<int,int>> enemies;
    for (int r = 0; r < nRows; r++)
        for (int c = 0; c < nCols; c++)
            if (a[r][c] == 'X')
                enemies.emplace_back(r, c), a[r][c] = '.';
    // находим расстояния от старта до всех убежищ:
    vector distS(nRows, vector(nCols, inf));
    queue<pair<int,int>> que;
    que.push({startRow, startCol});
    distS[startRow][startCol] = 0;
    while (que.size()) {
        auto [r, c] = que.front();
        que.pop();
        if (a[r][c] == 'T')
            continue;
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++)
                if (dr * dr + dc * dc == 1) {
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= nRows || nc < 0 || nc >= nCols) continue;
                    if (a[nr][nc] != '#' && distS[nr][nc] == inf) {
                        distS[nr][nc] = distS[r][c] + 1;
                        que.push({nr, nc});
                    }
                }
    }
    // находим расстояния от преследователей до всех убежищ:
    vector distF(nRows, vector(nCols, inf));
    for (const auto &[r,c] : enemies)
        que.push({r, c}), distF[r][c] = 0;
    while (que.size()) {
        auto [r, c] = que.front();
        que.pop();
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++)
                if (dr * dr + dc * dc == 1) {
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= nRows || nc < 0 || nc >= nCols) continue;
                    if (a[nr][nc] != '#' && distF[nr][nc] == inf) {
                        distF[nr][nc] = distF[r][c] + 1;
                        que.push({nr, nc});
                    }
                }
    }
    // считаем ответ:
    int answ{};
    for (int r = 0; r < nRows; r++)
        for (int c = 0; c < nCols; c++)
            if (a[r][c] == 'T' && distS[r][c] < distF[r][c])
                answ++;
    cout << answ << '\n';
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt = 1; cin >> tt;
    while (tt --> 0) solve();
    return 0;
}
