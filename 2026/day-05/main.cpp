#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>

using namespace std;

int replace(int x, int a, int b)
{
    int y = 0, tens = 1;

    if (x == 0 && a == 0)
        y += b;

    while (x > 0)
    {
        y += (x % 10) == a ? b : (x % 10) * tens;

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

int process(vector<string> steps)
{
    // I should have used regex but I'm doing it the lazy way
    int start = 0;

    for (int i = 0; i < steps.size(); i++)
    {
        if (steps[i] == "[bksp]")
        {
            start /= 10;
        }
        else if (steps[i] == "[oct]")
        {
            start = oct(start);
        }
        else if (steps[i][1] == '*')
        {
            start *= (steps[i][2] - 48);
        }
        else if (steps[i][1] == '/')
        {
            start /= (steps[i][2] - 48);
        }
        else if (steps[i][2] == '-')
        {
            start = replace(start, (steps[i][1] - 48), (steps[i][4] - 48));
        }
        else if (steps[i].size() == 3)
        {
            start *= 10;
            start += (steps[i][1] - 48);
        }
    }

    return start;
}

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    vector<string> buttons;
    buttons.push_back("[]");

    string s;
    while (cin >> s)
        buttons.push_back(s);

    set<int> items;
    int ans = 0;
    for (int i = 0; i < buttons.size(); i++)
    {
        for (int j = 0; j < buttons.size(); j++)
        {
            for (int k = 0; k < buttons.size(); k++)
            {
                items.insert(process({buttons[i], buttons[j], buttons[k]}));
            }
        }
    }

    for (auto i : items)
    {
        ans += i;
    }
    cout << ans << "\n";

    return 0;
}