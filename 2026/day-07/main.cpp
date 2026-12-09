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

map<string, pair<int, int>> location;
map<string, pair<string, pair<int, int>>> from;
map<string, pair<string, string>> between;

pair<int, int> process(string s)
{
    if (location.count(s) > 0)
    {
        return location[s];
    }

    else if (from.count(s) > 0)
    {
        pair<int, int> ps = process(from[s].first);
        return make_pair(ps.first + from[s].second.first, ps.second + from[s].second.second);
    }
    else if (between.count(s) > 0)
    {
        pair<int, int> p1 = process(between[s].first);
        pair<int, int> p2 = process(between[s].second);
        return make_pair((p1.first + p2.first) / 2, (p1.second + p2.second) / 2);
    }

    return {0, 0}; // I feel this is illegal but I dont have a proof
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    string s;

    while (getline(cin, s))
    {
        smatch match;

        regex p_is_at("([A-Z]+) is at (\\d+),(\\d+)");
        regex p_is_from("([A-Z]+) is ([+-]+\\d+),([+-]+\\d+) from ([A-Z]+)");
        regex p_is_between("([A-Z]+) is between ([A-Z]*) and ([A-Z]+)");

        if (regex_search(s, match, p_is_at))
            location[match[1].str()] = make_pair(stoi(match[2].str()), stoi(match[3].str()));
        else if (regex_search(s, match, p_is_from))
            from[match[1].str()] = make_pair(match[4].str(), make_pair(stoi(match[2].str()), stoi(match[3].str())));
        else if (regex_search(s, match, p_is_between))
            between[match[1].str()] = make_pair(match[2].str(), match[3].str());
    }

    pair<int, int> sh = process("SHOVEL");

    cout << sh.first << "," << sh.second << "\n";

    return 0;
}