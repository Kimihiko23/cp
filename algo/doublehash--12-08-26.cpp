#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define ll long long
#define se second
#define siesta main
using namespace std;

const int N = 1e6 + 23;
const int MOD1 = 1000020409;
const int MOD = 1e9 + 7;
const int base = 256;

int p1[N], p2[N], pre1[N], pre2[N];
string a, b;
int n, m;
int x = 0;
int add(int a, int b, int mod)
{
    return (a + b) % mod;
}

int mul(int a, int b, int mod)
{
    return (a * b) % mod;
}

int sub(int a, int b, int mod)
{
    return ((a - b) % mod + mod) % mod;
}

int f(int l, int r)
{
    int h1 = sub(pre1[r], mul(p1[r - l + 1], pre1[l - 1], MOD1), MOD1);
    int h2 = sub(pre2[r], mul(p2[r - l + 1], pre2[l - 1], MOD), MOD);
    return (h1 << 32) | h2;
}

void read()
{
    cin >> a >> b;
    n = a.size();
    a = " " + a;
    m = b.size();
    b = " " + b;
    p1[0] = p2[0] = 1;
}

void solve()
{
    for (int i = 1; i <= max(n, m); i++)
    {
        p1[i] = mul(p1[i - 1], base, MOD1);
        p2[i] = mul(p2[i - 1], base, MOD);
    }
    for (int i = 1; i <= n; i++)
    {
        pre1[i] = add(mul(pre1[i - 1], base, MOD1), a[i], MOD1);
        pre2[i] = add(mul(pre2[i - 1], base, MOD), a[i], MOD);
    }

    int x1 = 0, x2 = 0;
    for (int i = 1; i <= m; i++)
    {
        x1 = add(mul(x1, base, MOD1), b[i], MOD1);
        x2 = add(mul(x2, base, MOD), b[i], MOD);
    }
    x = (x1 << 32) | x2;

    for (int i = 1; i <= n - m + 1; i++)
    {
        if (f(i, i + m - 1) == x)
        {
            cout << i << " ";
        }
    }
}

siesta()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    read();
    solve();
}