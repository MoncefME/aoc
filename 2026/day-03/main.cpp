#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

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

    int c = s.length();

    int ans = 0;

    for (int k = 1; k < c; k++)
    {
        for (int vy = 0; vy < k; vy++)
        {

            int vx = k - vy;

            for (int i = 0; i < c; i++)
            {
                if (i + vy >= c || i + vx >= c || i + vx + vy >= c)
                    continue;

                for (int j = 0; j < c; j++)
                {
                    if (j + vx >= c || j - vy < 0 || j + k - 2 * vy >= c || j + k - 2 * vy < 0)
                        continue;

                    if (g[i][j] &&
                        g[i + vy][j + vx] &&
                        g[i + vx][j - vy] &&
                        g[i + vx + vy][j + vx - vy])
                    {

                        ans++;
                    }
                }
            }
        }
    }

    cout << ans << "\n";

    return 0;
}