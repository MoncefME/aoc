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

    long long x;

    map<long long, long long> m;

    while (cin >> x)
    {
        m[x]++;
    }

    vector<pair<long long, long long>> vp;

    for (auto mm : m)
    {
        vp.push_back({mm.second, mm.first});
    }

    sort(vp.rbegin(), vp.rend());

    long long ans = vp[0].second * vp[1].second * vp[2].second;

    cout << ans << "\n";

    return 0;
}