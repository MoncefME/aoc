#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>
#include <map>
#include <queue>

using namespace std;

map<int, map<int, int>> distances;

void dj(int s, map<int, vector<int>> adj)
{
    map<int, int> d_from_s;
    map<int, bool> seen;

    for (auto node : adj)
    {
        d_from_s[node.first] = 99999;
        seen[node.first] = false;
    }

    d_from_s[s] = 0;

    priority_queue<pair<int, int>> pq;
    pq.push({0, s});

    while (!pq.empty())
    {
        pair<int, int> tp = pq.top();
        int u = tp.second;
        pq.pop();

        if (seen[u])
            continue;

        seen[u] = true;

        for (auto neighbor : adj[u])
        {
            if (d_from_s[neighbor] > d_from_s[u] + 1)
            {
                d_from_s[neighbor] = d_from_s[u] + 1;
                pq.push({-1 * d_from_s[neighbor], neighbor});
            }
        }
    }

    distances[s] = d_from_s;
}

void bf(int node, int nb, vector<pair<int, int>> edges)
{
    map<int, int> dd;

    for (int i = 1; i <= nb; i++)
        dd[i] = 99999;

    dd[node] = 0;

    for (int i = 1; i <= nb - 1; i++)
    {
        for (auto [u, v] : edges)
        {
            dd[v] = min(dd[v], dd[u] + 1);
            dd[u] = min(dd[u], dd[v] + 1);
        }
    }

    distances[node] = dd;
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    string s, t;
    int node;

    vector<pair<int, int>> edges;
    map<int, int> card;
    map<int, vector<int>> adj_list;

    int size = 0;
    while (cin >> s)
    {
        t = "";
        for (int i = 0; i < s.length(); i++)
        {
            if (s[i] != '-' && s[i] != ',')
                t += s[i];

            if (s[i] == '-')
            {
                node = stoi(t);
                t = "";
            }

            if (s[i] == ',')
            {
                // bf
                // edges.push_back({stoi(t), node});
                // edges.push_back({node, stoi(t)});

                card[stoi(t)]++;
                card[node]++;

                adj_list[node].push_back(stoi(t));
                adj_list[stoi(t)].push_back(node);

                t = "";
            }
        }

        // bf
        // edges.push_back({stoi(t), node});
        // edges.push_back({node, stoi(t)});

        card[stoi(t)]++;
        card[node]++;

        adj_list[node].push_back(stoi(t));
        adj_list[stoi(t)].push_back(node);
    }

    vector<int> candidates, corners;

    for (auto xx : card)
    {
        size++;
        if (xx.second == 4)
            candidates.push_back(xx.first);
        if (xx.second == 2)
            corners.push_back(xx.first);
    }

    for (auto c : corners)
    {
        // time complexity for bellmanford is not ok , switched to djikstra
        // bf(c, size, edges);
        dj(c, adj_list);
    }

    for (auto c : candidates)
    {
        if (distances[corners[0]][c] == distances[corners[1]][c] && distances[corners[0]][c] == distances[corners[2]][c] && distances[corners[0]][c] == distances[corners[3]][c])
        {
            cout << c << "\n";
            break;
        }
    }

    return 0;
}