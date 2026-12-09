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
    smatch match;

    getline(cin, s);
    regex sd("Seed: ([a-z]+)");
    regex_search(s, match, sd);
    string r = match[1].str();

    getline(cin, s);
    regex st("Password start: (\\d+)");
    regex_search(s, match, st);
    int start = stoi(match[1].str());

    getline(cin, s);
    regex ln("Password length: (\\d+)");
    regex_search(s, match, ln);
    int length = stoi(match[1].str());

    int b = 1, i = -1;

    while (r.length() < start + length)
    {
        for (int j = i + b; j > i; j--)
            r += r[j];

        i++;
        b++;
    }

    cout << r.substr(start - 1, length);

    return 0;
}