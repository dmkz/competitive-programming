// Вердикт: OK, время: 46 мс, память: 0 КБ
#include <bits/stdc++.h>
using namespace std;
int n;
int ask(int x) {
    x %= n;
    if (x < 0) x += n;
    cout << "? " << x << endl;
    int result;
    cin >> result;
    return result;
}
void answer(int x, int y) {
    x %= n;
    if (x < 0) x += n;
    y %= n;
    if (y < 0) y += n;
    if (x > y) swap(x, y);
    cout << "! " << x << ' ' << y << endl;
}
void solve() {
    cin >> n;
    int d0 = ask(0);
    if (d0 == 0) {
        int d1 = ask(n/2);
        if (d1 == 0) {
            // 2 запроса
            answer(0, n/2);
            return;
        }
        if (ask(n/2-d1) == 0) {
            // 3 запроса
            answer(0, n/2-d1);
            return;
        }
        answer(0,n/2+d1);
        return;
    }
    int d1 = ask(d0);
    if (d1 == 0) {
        // одно из сокровищ точно в +d0
        // второе лежит на отрезке (d0, n-d0]
        int len = n-2*d0; // чётное число
        int half = len / 2;
        int mid = n-d0-half;
        int d2 = ask(mid);
        if (d2 == 0) {
            answer(d0, mid);
            return;
        }
        // очень аккуратно нужно с серединой - может указать на уже найденную точку:
        if (mid-d2 == d0) {
            answer(d0, mid+d2);
            return;
        }
        if (ask(mid-d2) == 0) {
            answer(d0, mid-d2);
            return;
        }
        answer(d0,mid+d2);
    } else {
        // одно из сокровищ точно в -d0
        // второе лежит на отрезке (d0, n-d0)
        int half = (n-2*d0)/2;
        int mid = d0 + half;
        int d2 = ask(mid);
        if (d2 == 0) {
            answer(mid, -d0);
            return;
        }
        if (ask(mid-d2)==0) {
            answer(mid-d2, -d0);
            return;
        }
        answer(mid+d2,-d0);
    }
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int tt = 1; cin >> tt;
    while (tt --> 0) solve();
    return 0;
}