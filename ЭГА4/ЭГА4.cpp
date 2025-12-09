#include <iostream>
#include <ctime>
#include <vector>
#include <variant>
#include <algorithm>
#include <random>
#include <math.h>
#include <string>
#include <iomanip>

using namespace std;

vector<vector<variant<float, string>>> ter;
string maxs = "";
float maxa = NULL;
int n;
double l = 7;
float lastMax;

string bin(int a)
{
	if (a < 0)
	{
		a = a + (1 << 7);
	}

	string out;

	if (a == 0) {
		out.append(l, '0');			return out;
	}

	while (a > 0)
	{
		out += a % 2 == 0 ? '0' : '1';
		a /= 2;
	}
	while (out.length() < l)
	{
		out.push_back('0');
	}
	reverse(begin(out), end(out));

	return out;
}

void land(int a, string b)
{
	int i = 0;
	vector <float> val;
	vector<variant<float, string>> row;

	for (i; i < 32; i++)
	{
		val.push_back(5 * sin(i) + log(i + 1));
	}

	for (i = 0; i < 32; i++)
	{
		row.clear();
		row.push_back((float)i);
		row.push_back(bin(i));
		row.push_back(val[i]);
		ter.push_back(row);
	}
}

bool check(string compWith, string comp)
{
	int fl = 0;
	for (int i = 0; i < comp.length(); i++)
	{
		if (comp[i] != compWith[i])	fl++;
	}

	return fl != 1 ? false : true;
}

void print(vector<vector<variant<float, string>>> obj)
{
	cout << "\nNeibourhood:\n";
	for (int i = 0; i < obj.size(); i++)
	{
		cout << get<string>(obj[i][1]) << "[" << fixed << setprecision(2) << get<float>(obj[i][2]) << "] | ";
	}
	cout << endl << endl;
}

void DFS(int j)
{
	vector<vector<variant<float, string>>> comp;
	vector<variant<float, string>> row;

	for (int i = 0; i < 32; i++)
	{
		if (check(get<string>(ter[i][1]), maxs))
		{
			row.clear();
			row.push_back(get<float>(ter[i][0]));
			row.push_back(get<string>(ter[i][1]));
			row.push_back(get<float>(ter[i][2]));
			comp.push_back(row);
		}
	}

	vector <int> val;

	for (int i = 0; i < comp.size(); i++)
	{
		val.push_back(i);
	}

	for (int i = comp.size() - 1; i >= 0; i--)
	{
		if (j > 100 || comp.empty()) return;

		while (val[i] >= comp.size())
		{
			val[i]--;
		}
		float current_value = get<float>(comp[val[i]][2]);
		cout << "Step #" << j << "\tMaxA: " << fixed << setprecision(2) << maxa << "\tMaxS: " << maxs << "\tval: " << fixed << setprecision(2) << current_value << '\t';
		print(comp);

		if (maxa < current_value)
		{
			maxa = current_value;
			maxs = get<string>(comp[val[i]][1]);
			cout << "\nMax has been changed!\n\n";
			j++;
			DFS(j);
			break;
		}
		comp.erase(comp.begin() + val[i]);
		val.erase(val.begin() + i);
		j++;
	}
}

void BFS(int j)
{
	vector<vector<variant<float, string>>> comp;
	vector<variant<float, string>> row;

	for (int i = 0; i < 32; i++)
	{
		if (check(get<string>(ter[i][1]), maxs))
		{
			row.clear();
			row.push_back(get<float>(ter[i][0]));
			row.push_back(get<string>(ter[i][1]));
			row.push_back(get<float>(ter[i][2]));
			comp.push_back(row);
		}
	}
	vector <int> val;

	for (int i = 0; i < comp.size(); i++)
	{
		val.push_back(i);
	}
	bool fl = false;

	lastMax = maxa;
	for (int i = 0; i < comp.size(); i++)
	{
		while (val[i] >= comp.size())
		{
			val[i]--;
		}

		float current_value = get<float>(comp[i][2]);
		if (maxa < current_value)
		{
			fl = true;
			lastMax = maxa;
			maxa = current_value;
			maxs = get<string>(comp[i][1]);
		}
	}
	cout << j << '\t' << fixed << setprecision(2) << maxa << '\t' << maxs << '\t' << fixed << setprecision(2) << lastMax << '\t';
	print(comp);
	comp.erase(comp.begin() + val[j]);
	val.erase(val.begin() + j);
	j++;
	if (!(j > n) && !comp.empty() && fl != false) BFS(j);
}


int main()
{
	srand(time(NULL));

	int maxIdx, i;

	land(rand(), bin(rand()));

	cout << "Enter n: ";
	cin >> n;

	for (i = 0; i < 32; i++)
	{
		cout << get<float>(ter[i][0]) << '\t' << get<string>(ter[i][1]) << '\t' << fixed << setprecision(2) << get<float>(ter[i][2]) << '\n';
	}

	for (n; n >= 0; n--) {
		switch (rand() % 3)
		{
		case(0): {
			cout << "\nMonte Carlo method:\n\n";
			maxIdx = 0;
			for (int i = 0; i < 10; i++)
			{
				int r = rand() % 32;
				float val = get<float>(ter[r][2]);
				string valBin = get<string>(ter[r][1]);

				cout << "Step " << i << "\tCurrent max: " << fixed << setprecision(2) << maxa << "\t" << maxs
					<< "\tCandidate: " << fixed << setprecision(2) << val << "\t" << valBin;

				if (maxa < val) {
					maxa = val;
					maxs = valBin;
					maxIdx = r;
					cout << "\nCHANGE!";
				}
				cout << endl;
			}
			break;
		}

		case(1): {
			cout << "\nDFS:\n\n";
			i = rand() % 32;
			float initial_value = get<float>(ter[i][2]);
			if (maxa < initial_value || maxa == NULL) {
				maxa = initial_value;
				maxs = get<string>(ter[i][1]);
			}
			DFS(0);
			break;
		}

		case(2): {
			cout << "\nBFS:\n\n";
			i = rand() % 32;
			float initial_value_bfs = get<float>(ter[i][2]);
			if (maxa < initial_value_bfs || maxa == NULL) {
				maxa = initial_value_bfs;
				maxs = get<string>(ter[i][1]);
			}
			BFS(0);
			break;
		}
		}
		cout << "Result: " << fixed << setprecision(2) << maxa << '\t' << maxs << endl;
	}
}


//------------------------------------------------------------------------------------------------------------------------------------------------------

//#include <iostream>
//#include <ctime>
//#include <vector>
//#include <variant>
//#include <algorithm>
//#include <random>
//#include <math.h>
//#include <string>
//
//using namespace std;
//
//vector<vector<variant<float, string>>> ter;
//string maxs = "";
//float maxa = NULL;
//int n;
//double l = 7;
//float lastMax;
//
//string bin(int a)
//{
//	if (a < 0)
//	{
//		a = a + (1 << 7);
//	}
//
//	string out;
//
//	if (a == 0) {
//		out.append(l, '0');			return out;
//	}
//
//	while (a > 0)
//	{
//		out += a % 2 == 0 ? '0' : '1';
//		a /= 2;
//	}
//	while (out.length() < l)
//	{
//		out.push_back('0');
//	}
//	reverse(begin(out), end(out));
//
//	return out;
//}
//
//void land(int a, string b)
//{
//	int i = 0;
//	vector <float> val;
//	vector<variant<float, string>> row;
//
//	for (i; i < 32; i++)
//	{
//		val.push_back(5 * sin(i) + log(i + 1));
//	}
//
//	for (i = 0; i < 32; i++)
//	{
//		row.clear();
//		row.push_back((float)i); 
//		row.push_back(bin(i));
//		row.push_back(val[i]);
//		ter.push_back(row);
//	}
//}
//
//bool check(string compWith, string comp)
//{
//	int fl = 0;
//	for (int i = 0; i < comp.length(); i++)
//	{
//		if (comp[i] != compWith[i])	fl++;
//	}
//
//	return fl != 1 ? false : true;
//}
//
//void print(vector<vector<variant<float, string>>> obj)
//{
//	cout << "\nNeibourhood:\n";
//	for (int i = 0; i < obj.size(); i++)
//	{
//		cout << get<float>(obj[i][0]) << " " << get<string>(obj[i][1]) << " | ";
//	}
//	cout << endl << endl;
//}
//
//void DFS(int j)
//{
//	vector<vector<variant<float, string>>> comp;
//	vector<variant<float, string>> row;
//
//	for (int i = 0; i < 32; i++)
//	{
//		if (check(get<string>(ter[i][1]), maxs))
//		{
//			row.clear();
//			row.push_back(get<float>(ter[i][0]));
//			row.push_back(get<string>(ter[i][1])); 
//			row.push_back(get<float>(ter[i][2])); 
//			comp.push_back(row);
//		}
//	}
//
//	vector <int> val;
//
//	for (int i = 0; i < comp.size(); i++)
//	{
//		val.push_back(i);
//	}
//
//	for (int i = comp.size() - 1; i >= 0; i--)
//	{
//		if (j > 100 || comp.empty()) return;
//
//		while (val[i] >= comp.size())
//		{
//			val[i]--;
//		}
//		float current_value = get<float>(comp[val[i]][2]); 
//		cout << "Step #" << j << "\tMaxA: " << maxa << "\tMaxS: " << maxs << "\tval: " << current_value << '\t';
//		print(comp);
//
//		if (maxa < current_value) 
//		{
//			maxa = current_value;
//			maxs = get<string>(comp[val[i]][1]);
//			cout << "\nMax has been changed!\n\n";
//			j++;
//			DFS(j);
//			break;
//		}
//		comp.erase(comp.begin() + val[i]);
//		val.erase(val.begin() + i);
//		j++;
//	}
//}
//
//void BFS(int j)
//{
//	vector<vector<variant<float, string>>> comp;
//	vector<variant<float, string>> row;
//
//	for (int i = 0; i < 32; i++)
//	{
//		if (check(get<string>(ter[i][1]), maxs))
//		{
//			row.clear();
//			row.push_back(get<float>(ter[i][0])); 
//			row.push_back(get<string>(ter[i][1]));
//			row.push_back(get<float>(ter[i][2])); 
//			comp.push_back(row);
//		}
//	}
//	vector <int> val;
//
//	for (int i = 0; i < comp.size(); i++)
//	{
//		val.push_back(i);
//	}
//	bool fl = false;
//
//	lastMax = maxa;
//	for (int i = 0; i < comp.size(); i++)
//	{
//		while (val[i] >= comp.size())
//		{
//			val[i]--;
//		}
//
//		float current_value = get<float>(comp[i][2]); 
//		if (maxa < current_value) 
//		{
//			fl = true;
//			lastMax = maxa;
//			maxa = current_value;
//			maxs = get<string>(comp[i][1]);
//		}
//	}
//	cout << j << '\t' << maxa << '\t' << maxs << '\t' << lastMax << '\t';
//	print(comp);
//	comp.erase(comp.begin() + val[j]);
//	val.erase(val.begin() + j);
//	j++;
//	if (!(j > n) && !comp.empty() && fl != false) BFS(j);
//}
//
//
//int main()
//{
//	srand(time(NULL));
//
//	int maxIdx, i;
//
//	land(rand(), bin(rand()));
//
//	cout << "Enter n: ";
//	cin >> n;
//
//	for (i = 0; i < 32; i++)
//	{
//		cout << get<float>(ter[i][0]) << '\t' << get<string>(ter[i][1]) << '\t' << get<float>(ter[i][2]) << '\n';
//	}
//
//	for (n; n >= 0; n--) {
//		switch (rand() % 3)
//			//switch (0)
//		{
//		case(0):{
//			cout << "\nMonte Carlo method:\n\n";
//			maxIdx = 0;
//			for (int i = 0; i < 10; i++)
//			{
//				int r = rand() % 32;
//				float val = get<float>(ter[r][2]);
//				string valBin = get<string>(ter[r][1]);
//				float formulaValue = get<float>(ter[r][2]);
//
//				cout << "Step " << i << "\tCurrent max: " << maxa << "\t" << maxs
//					<< "\tCandidate: " << val << "\t" << valBin;
//
//				if (maxa < val) {
//					maxa = val;
//					maxs = valBin;
//					maxIdx = r;
//					cout << "\nCHANGE!";
//				}
//				cout << endl;
//			}
//			break;
//		}
//
//		case(1):{
//			cout << "\nDFS:\n\n";
//			i = rand() % 32;
//			float initial_value = get<float>(ter[i][2]);
//			if (maxa < initial_value || maxa == NULL) {
//				maxa = initial_value;
//				maxs = get<string>(ter[i][1]);
//			}
//			DFS(0);
//			break;
//		}
//
//		case(2): {
//			cout << "\nBFS:\n\n";
//			i = rand() % 32;
//			float initial_value_bfs = get<float>(ter[i][2]);
//			if (maxa < initial_value_bfs || maxa == NULL) {
//				maxa = initial_value_bfs;
//				maxs = get<string>(ter[i][1]);
//			}
//			BFS(0);
//			break;
//		}
//		}
//		cout << "Result: " << maxa << '\t' << maxs << endl;
//	}
//}

//--------------------------------------------------------------------------------------------------------------------------------------------------

//#include <iostream>
//#include <ctime>
//#include <vector>
//#include <variant>
//#include <algorithm>
//#include <random>
//#include <math.h>
//#include <string>
//
//using namespace std;
//
//vector<vector<variant<int, string>>> ter;
//string maxs = "";
//int maxa = NULL;
//int n;
//double l = 7;
//int lastMax;
//
//string bin(int a)
//{
//	if (a < 0)
//	{
//		a = a + (1 << 7);
//	}
//
//	string out;
//	
//	if (a == 0) {
//		out.append(l, '0');			return out;
//	}
//
//	while (a > 0)
//	{
//		out += a % 2 == 0 ? '0' : '1';
//		a /= 2;
//	}
//	while (out.length() < l)
//	{
//		out.push_back('0');
//	}
//	reverse(begin(out), end(out));
//
//	return out;
//}
//
//void land(int a, string b)
//{
//	int i = 0;
//	vector <int> val;
//	vector<variant<int, string>> row;
//
//	for (i; i < 32; i++)
//	{
//		val.push_back(5 * sin(i) + log(i + 1));
//	}
//
//	for (i = 0; i < 32; i++)
//	{
//		row.clear();
//		row.push_back(i);
//		row.push_back(bin(i));
//		row.push_back(val[i]);
//		ter.push_back(row);
//	}
//}
//
//bool check(string compWith, string comp)
//{
//	int fl = 0;
//	for (int i = 0; i < comp.length(); i++)
//	{
//		if (comp[i] != compWith[i])	fl++;
//	}
//
//	return fl != 1 ? false : true;
//}
//
//void print(vector<vector<variant<int, string>>> obj)
//{
//	cout << "\nNeibourhood:\n";
//	for (int i = 0; i < obj.size(); i++)
//	{
//		cout << get<int>(obj[i][0]) << " " << get<string>(obj[i][1]) << " | ";
//	}
//	cout << endl << endl;
//}
//
//void DFS(int j)
//{
//	vector<vector<variant<int, string>>> comp;
//	vector<variant<int, string>> row;
//
//	for (int i = 0; i < 32; i++)
//	{
//		if (check(get<string>(ter[i][1]), maxs))
//		{
//			row.clear();
//			row.push_back(get<int>(ter[i][0]));
//			row.push_back(get<string>(ter[i][1]));
//			row.push_back(get<int>(ter[i][2]));
//			comp.push_back(row);
//		}
//	}
//
//	vector <int> val;
//
//	for (int i = 0; i < comp.size(); i++)
//	{
//		val.push_back(i);
//	}
//
//	for (int i = comp.size() - 1; i >= 0; i--)
//	{
//		if (j > 100 || comp.empty()) return;
//
//		while (val[i] >= comp.size())
//		{
//			val[i]--;
//		}
//		cout << "Step #" << j << "\tMaxA: " << maxa << "\tMaxS: " << maxs << "\tval: " << get<int>(comp[val[i]][0]) << '\t';
//		print(comp);
//
//		if (maxa < get<int>(comp[val[i]][0]))
//		{
//			maxa = get<int>(comp[val[i]][0]);
//			maxs = get<string>(comp[val[i]][1]);
//			cout << "\nMax has been changed!\n\n";
//			j++;
//			DFS(j);
//			break;
//		}
//		comp.erase(comp.begin() + val[i]);
//		val.erase(val.begin() + i);
//		j++;
//	}
//}
//
//void BFS(int j)
//{
//	vector<vector<variant<int, string>>> comp;
//	vector<variant<int, string>> row;
//
//	for (int i = 0; i < 32; i++)
//	{
//		if (check(get<string>(ter[i][1]), maxs))
//		{
//			row.clear();
//			row.push_back(get<int>(ter[i][0]));
//			row.push_back(get<string>(ter[i][1]));
//			row.push_back(get<int>(ter[i][2])); 
//			comp.push_back(row);
//		}
//	}
//	vector <int> val;
//
//	for (int i = 0; i < comp.size(); i++)
//	{
//		val.push_back(i);
//	}
//	bool fl = false;
//
//		lastMax = maxa;
//	for (int i = 0; i < comp.size(); i++)
//	{
//		while (val[i] >= comp.size())
//		{
//			val[i]--;
//		}
//
//		if (maxa < get<int>(comp[i][0]))
//		{
//			fl = true;
//			lastMax = maxa;
//			maxa = get<int>(comp[i][0]);
//			maxs = get<string>(comp[i][1]);
//		}
//	}
//	cout << j << '\t' << maxa << '\t' << maxs << '\t' << lastMax << '\t';
//	print(comp);
//	comp.erase(comp.begin() + val[j]);
//	val.erase(val.begin() + j);
//	j++;
//	if (!(j > n) && !comp.empty() && fl != false) BFS(j);
//
//}
//
//
//int main()
//{
//	srand(time(NULL));
//
//	int maxIdx ,i;
//
//	land(rand(), bin(rand()));
//
//	cout << "Enter n: ";
//	cin >> n;
//
//	for (i = 0; i < 32; i++)
//	{
//		cout << get<int>(ter[i][0]) << '\t' << get<string>(ter[i][1]) << '\t' << get<int>(ter[i][2]) << '\n';
//	}
//
//	for (n; n >= 0; n--) {
//		switch (rand() % 3)
//		//switch (0)
//		{
//		case(0):
//			cout << "\nMonte Carlo method:\n\n";
//			maxIdx = 0;
//			for (int i = 0; i < 10; i++)
//			{
//				int r = rand() % 32;
//				int val = get<int>(ter[r][0]);
//				string valBin = get<string>(ter[r][1]);
//				int formulaValue = get<int>(ter[r][2]); 
//
//				cout << "Step " << i << "\tCurrent max: " << maxa << "\t" << maxs
//					<< "\tCandidate: " << val << "\t" << valBin;
//
//				if (maxa < val) {
//					maxa = val;
//					maxs = valBin;
//					maxIdx = r;
//					cout << "\nCHANGE!";
//				}
//				cout << endl;
//			}
//			break;
//
//		case(1):
//			cout << "\nDFS:\n\n";
//			i = rand() % 32;
//			if (maxa < get<int>(ter[i][0]) || maxa == NULL) {
//				maxa = get<int>(ter[i][0]);
//				maxs = get<string>(ter[i][1]);
//			}
//			DFS(0);
//			break;
//
//		case(2):
//			cout << "\nBFS:\n\n";
//			i = rand() % 32;
//			if (maxa < get<int>(ter[i][0]) || maxa == NULL) {
//				maxa = get<int>(ter[i][0]);
//				maxs = get<string>(ter[i][1]);
//			}
//			BFS(0);
//			break;
//		}
//		cout << "Result: " << maxa << '\t' << maxs << endl;
//	}
//}