#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

class Person
{
private:
	int PERSON_ID;
	int tasks;
	int time;
	int score;
	int failTasks;

public:
	Person(int ID) : PERSON_ID(ID) {
		tasks = rand() % 6;
		time = 60 + rand() % 241;
		score = rand() % 26;
		failTasks = rand() % 21;
	}

	bool operator<(const Person& other) const
	{
		if (score != other.score) {
			return score > other.score;
		}

		if (tasks != other.tasks)
		{
			return tasks > other.tasks;
		}

		if (time != other.time)
		{
			return time < other.time;
		}

		if (failTasks != other.failTasks)
		{
			return failTasks < other.failTasks;
		}

		return PERSON_ID < other.PERSON_ID;
	}

	static void printHead()
	{
		for (int i = 0; i < 97; i++)
		{
			cout << "-";
		}
		
		cout << endl;

		cout << "|\tPERSON_ID\t|\tSCORE\t|\tTASKS\t|\tTIME\t|\tFAILTASKS\t|\n";
		
		for (int i = 0; i < 97; i++)
		{
			cout << "-";
		}
		
		cout << endl;
	}

	friend ostream& operator<<(ostream& os, const Person& person)
	{
		os << "|\t" << person.PERSON_ID << "\t|"
			<< "\t" << person.score << "\t|"
			<< "\t" << person.tasks << "\t|"
			<< "\t" << person.time << "\t|"
			<< "\t" << person.failTasks << "\t|\n";

		return os;
	}
};

template <typename TYPE>
class Sort
{
private:
	static vector<TYPE*> copyArray(TYPE** arr, int n)
	{
		vector<TYPE*> res(n);

		for (int i = 0; i < n; i++)
		{
			res[i] = arr[i];
		}

		return res;
	}
	static int merge_series(TYPE** A, int b, int c, int e, TYPE** D)
	{
		int i = b, j = c + 1, k = b;
		int comps = 0;

		while (i <= c && j <= e)
		{
			comps++;

			if (*A[i] < *A[j])
			{
				D[k++] = A[i++];
			}
			else {
				D[k++] = A[j++];
			}
		}

		while (i <= c) D[k++] = A[i++];
		while (j <= e) D[k++] = A[j++];

		return comps;
	}

public:
	static vector<TYPE*> bubble_sort(TYPE** arr, int n)
	{
		vector<TYPE*> result = copyArray(arr, n);
		for (int m = n; m > 1; m--)
		{
			for (int i = 0; i < m - 1; i++)
			{
				if (*result[i + 1] < *result[i])
				{
					swap(result[i], result[i + 1]);
				}
			}
		}

		return result;
	}

	static vector<TYPE*> merge_sort(TYPE** arr, int n)
	{
		vector<TYPE*> result = copyArray(arr, n);
		TYPE** buffer = new TYPE * [n];

		for (int s = 1; s < n; s *= 2)
		{
			for (int b = 0; b < n; b += s * 2)
			{
				int c = min(b + s - 1, n - 1);
				int e = min(c + s, n - 1);
				merge_series(result.data(), b, c, e, buffer);
			}

			for (int b = 0; b < n; b++)
			{
				result[b] = buffer[b];
			}
		}

		delete[] buffer;
		return result;
	}

	static vector<TYPE*> shell_sort(TYPE** arr, int n)
	{
		int i, j, h;
		vector<TYPE*> result = copyArray(arr, n);

		for (h = 1; h <= n / 9; h = h * 3 + 1);

		while (h >= 1)
		{
			for (i = h; i < n; i++)
			{
				for (j = i - h; j >= 0; j -= h)
				{
					if (*result[j] < *result[j + h])
					{
						swap(result[j], result[j + h]);
					}
					else {
						break;
					}
				}
			}

			h = (h - 1) / 3;
		}

		return result;
	}

	static bool isSorted(TYPE** arr, int n)
	{
		for (int i = 0; i < n; i++)
		{
			if (*arr[i] < *arr[i + 1]) return false;
		}

		return true;
	}
};

void printResult(const string& title, const vector<Person*>& res)
{
	cout << "\n>>> " << title << endl;
	Person::printHead();
	for (auto p : res) cout << *p << endl;
}

int main()
{
	system("chcp 1251 > nul");
	srand(time(NULL));
	const int N = 10;

	Person* person[N];

	for (int i = 0; i < N; i++)
	{
		person[i] = new Person(i + 1);
	}

	Person::printHead();
	for (int i = 0; i < N; i++)
	{
		cout << *person[i] << endl;
	}

	auto resBubble = Sort<Person>::bubble_sort(person, N);
	auto resShell = Sort<Person>::shell_sort(person, N);
	auto resMerge = Sort<Person>::merge_sort(person, N);

	printResult("ПУЗЫРЕК", resBubble);
	printResult("ШЕЛЛ", resShell);
	printResult("РЕККУРЕНТНОЕ СЛИЯНИЕ", resMerge);

	cout << "\nПроверка оригинала ещё раз\n";
	Person::printHead();
	for (int i = 0; i < N; i++)
	{
		cout << *person[i] << endl;
	}

	for (int i = 0; i < N; i++)
	{
		delete person[i];
	}

	system("pause > nul");
	return 0;
}