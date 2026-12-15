
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <regex>
#include <stack>

using namespace std;

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    string s;

    long long x, y;

    long long start = 2026;

    while (getline(cin, s))
    {
        smatch match;

        regex plus_("acc = acc \\+ ([+-]*\\d*)$");
        regex minus_("acc = ([+-]*\\d+) \\- acc$");
        regex plus_if("acc = acc \\+ ([+-]*\\d+) if acc ([><]*) ([+-]*\\d*)");
        regex minus_if("acc = ([+-]*\\d+) \\- acc if acc ([><]+) ([+-]*\\d*)$");

        if (regex_search(s, match, plus_))
        {
            x = stol(match[1].str());
            start += x;
        }
        else if (regex_search(s, match, minus_))
        {
            x = stol(match[1].str());
            start = x - start;
        }
        else if (regex_search(s, match, plus_if))
        {
            x = stol(match[1].str());
            y = stol(match[3].str());

            if (match[2].str()[0] == '<')
            {
                if (start < y)
                {
                    start += x;
                }
            }
            else if (match[2].str()[0] == '>')
            {
                if (start > y)
                {
                    start += x;
                }
            }
        }
        else if (regex_search(s, match, minus_if))
        {
            x = stol(match[1].str());
            y = stol(match[3].str());

            if (match[2].str()[0] == '<')
            {
                if (start < y)
                {
                    start = x - start;
                }
            }
            else if (match[2].str()[0] == '>')
            {
                if (start > y)
                {
                    start = x - start;
                }
            }
        }
    }

    cout << start << "\n";
    return 0;
}
