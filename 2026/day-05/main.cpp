#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>
#include <map>

using namespace std;

array<bool, 10000> seen;
vector<string> buttons;

int num(char c)
{
    return c - 48;
}

int replace(int x, int a, int b)
{
    int y = 0, tens = 1;

    if (x == 0 && a == 0)
        y += b;

    while (x > 0)
    {

        int u = x % 10;
        y += ((u == a ? b : u) * tens);
        tens *= 10;

        x /= 10;
    }

    return y;
}

int oct(int x)
{
    int ans = 0, pow = 1;

    while (x > 0)
    {
        ans += (x % 8) * pow;
        pow *= 10;
        x /= 8;
    }

    return ans;
}

int process(int input, string s)
{
    // I should have used regex , but I'm lazy

    if (s == "[bksp]")
    {
        input /= 10;
    }
    else if (s == "[oct]")
    {
        if (oct(input) < 10000)
            input = oct(input);
    }
    else if (s[1] == '*')
    {
        if (input * (num(s[2])) < 10000)
            input *= num(s[2]);
    }
    else if (s[1] == '/')
    {
        input /= num(s[2]);
    }
    else if (s[2] == '-')
    {
        input = replace(input, num(s[1]), num(s[4]));
    }
    else if (s.size() == 3)
    {
        if (input * 10 + num(s[1]) < 10000)
            input = input * 10 + num(s[1]);
    }

    return input;
}

void dfs(int x)
{
    if (seen[x])
        return;

    seen[x] = true;

    for (auto step : buttons)
        dfs(process(x, step));
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    string s;
    while (cin >> s)
        buttons.push_back(s);

    dfs(0);

    int ans = 0;
    for (int i = 0; i < 10000; i++)
    {
        if (seen[i])
            ans += i;
    }

    cout << ans << "\n";

    return 0;
}