#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <stack>

using namespace std;

int main()
{

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    string s;
    cin >> s;

    map<char, int> f;

    for (int i = 0; i < s.length(); i++)
    {
        f[s[i]]++;
    }

    string r = "";

    for (char cc : "rvbgyo")
    {
        for (int i = 0; i < f[cc]; i++)
        {
            r += cc;
        }
    }

    int ans = 0;

    char cur = 'r';

    map<char, map<char, int>> d = {
        {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
        {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
        {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
        {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
        {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
        {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}}};

    for (int i = 0; i < r.length(); i++)
    {
        ans += d[cur][r[i]];
        cur = r[i];
    }

    cout << ans;
    return 0;
}