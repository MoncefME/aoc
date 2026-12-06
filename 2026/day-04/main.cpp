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

    string s_concat = "";

    while (cin >> s)
        s_concat += s;

    int len = s_concat.length();

    for (int b_size = 1; b_size <= len; b_size++)
    {
        string block = s_concat.substr(0, b_size);
        string r_block = "";

        for (int i = 0; i < block.length(); i++)
        {
            if (block[i] == '?')
            {
                j = i + b_size;
                while (j < len && s_concat[j] == '?')
                    j += b_size;

                if (j < len)
                    block[i] = s_concat[j];
            }
        }

        while (r_block.length() < len)
            r_block += block;

        r_block = r_block.substr(0, len);

        bool ok = true;

        for (int i = 0; i < s_concat.length(); i++)
        {
            ok &= (s_concat[i] == '?' || r_block[i] == '?' || r_block[i] == s_concat[i]);
        }

        if (ok)
        {
            ans += b_size;
            break;
        }
    }

    cout << ans << "\n";

    return 0;
}
