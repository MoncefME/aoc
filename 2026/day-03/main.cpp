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

    vector<vector<bool>> g;

    string s;

    while (cin >> s)
    {
        vector<bool> t;
        for (int i = 0; i < s.length(); i++)
        {
            t.push_back(s[i] == '#');
        }
        g.push_back(t);
    }

    int mx = g[0].size();

    int ans = 0;

    for (int k = 2; k <= mx; k++)
    {
        for (int i = 0; i < mx; i++)
        {
            if (i + k - 1 >= mx)
                continue;

            for (int j = 0; j < mx; j++)
            {
                if (j + k - 1 >= mx)
                    continue;

                if (g[i][j] && g[i][j + k - 1] && g[i + k - 1][j] && g[i + k - 1][j + k - 1])
                    ans++;
            }
        }
    }

    cout << ans << "\n";
    return 0;
}