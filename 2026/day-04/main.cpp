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

    int ans = 0, j;

    while (cin >> s)
    {
        int len = s.length();

        for (int b_size = 1; b_size <= len; b_size++)
        {
            string block = s.substr(0, b_size);
            string r_block = "";

            for (int i = 0; i < block.length(); i++)
            {
                if (block[i] == '?')
                {
                    j = i + b_size;
                    while (j < s.length() && s[j] == '?')
                        j += b_size;

                    if (j < s.length())
                        block[i] = s[j];
                }
            }

            while (r_block.length() < s.length())
                r_block += block;

            r_block = r_block.substr(0, s.length());

            bool ok = true;

            for (int i = 0; i < s.length(); i++)
            {
                ok &= (s[i] == '?' || r_block[i] == '?' || r_block[i] == s[i]);
            }

            if (ok)
            {
                ans += b_size;
                break;
            }
        }
    }

    cout << ans << "\n";

    return 0;
}
