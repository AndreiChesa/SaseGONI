#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

ifstream f("saseg.in");
ofstream g("saseg.out");

const int NMAX = 100005;
int test,n,m;
pair<int, int> perechi[NMAX];

int main()
{
	cin >> test >> n >> m;
	vector<bool> stadiu;
	for (int i = 1; i <= n; i++)
	{
		bool x;
		cin >> x;
		stadiu.push_back(x);
	}

	for (int i = 1; i <= m; i++)
	{
		cin >> perechi[i].first >> perechi[i].second;
	}

	vector<int> presupuneri(n, 1);
	vector<int> posibilititati;

	for (int i = m; i >= 1; i--)
	{
		if (stadiu[perechi[i].first - 1] == 0 || stadiu[perechi[i].second - 1] == 0 ||
			presupuneri[perechi[i].first - 1] == 0 || presupuneri[perechi[i].second - 1] == 0)
		{
			presupuneri[perechi[i].first - 1] = 0;
			presupuneri[perechi[i].second - 1] = 0;
		}
	}
	for (int i = 0; i <= n - 1; i++)
	{
		if (stadiu[i] == 0)
		{
			presupuneri[i] = 0;
		}
	}

	if (test == 1)
	{
		for(auto it : presupuneri)
		{
			cout << it;
		}
	}
	else {
		vector<bool> bune (n+1);
		vector<pair<int, int>> temporar (n+1);
		for (int i = 0; i < n; i++)
		{
			bune[i+1] = 1;
			if (presupuneri[i] == 1)
			{
				temporar[i+1].first = 1;
				temporar[i+1].second = i+1;
			}
			else {
				temporar[i+1].first = 0;
				temporar[i+1].second = i+1;
				//second pozitia
			}
		}

		for (int i = 1; i <= m; i++)
		{
			int a = perechi[i].first;
			int b = perechi[i].second;
			pair<int, int> temp = temporar[a];

			if (temp.first == 0)
			{
				temp = temporar[b];
			}
			else if (temporar[b].first == 1 && temp.first == 1)
			{
				if (temporar[b].second != temp.second)
				{
					temp.first = 2;
					temp.second = 0;
				}
			}
			else if (temporar[b].first == 0)
			{
			}
			else {
				temp.first = 2;
				temp.second = 0;
			}
			temporar[a] = temp;
			temporar[b] = temp;
		}

		for (int i = 1; i <= n; i++)
		{
			if (temporar[i].first == 1)
			{
				bune[temporar[i].second] = 0;
			}
		}

		for (int i = 1; i <= n; i++)
		{
			cout << bune[i];
		}
	}
}