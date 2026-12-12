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

long long rlen;

pair<long long, long long> pos(long long x)
{

    if (x <= rlen)
        return make_pair(-1, -1);
    else
        x -= rlen;

    double d = ceil((sqrt(8 * x + 1) - 1) / 2);

    long long i = d;
    long long j = x - (i * (i - 1) / 2);

    return make_pair(i, j);
}

long long origin(long long x)
{
    bool stop = false;
    pair<long long, long long> p;

    while (!stop)
    {
        p = pos(x);

        if (p.first == -1 && p.second == -1)
        {
            stop = true;
        }
        else
        {
            x = (p.first * 2 - p.second);
        }
    }
    return x;
}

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
    long long start = stoi(match[1].str());

    getline(cin, s);
    regex ln("Password length: (\\d+)");
    regex_search(s, match, ln);
    long long length = stoi(match[1].str());

    rlen = r.length();

    start += 100000000000000;

    for (int i = 0; i < length; i++)
    {
        cout << r[origin(start + i) - 1];
    }

    return 0;
}
