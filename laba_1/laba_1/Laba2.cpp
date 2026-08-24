#include "Laba2.h"
#include "functions.h"
#include "Extensions.h"
using namespace std;

void Laba2() {
	setlocale(LC_ALL, "Russian");
	bool needContinue = true;

	while (needContinue)
	{
		int input = SafeInput("Пожалуйста, укажите откуда будет производиться ввод. 0 - консоль, 1 - файл.");
		int output = SafeInput("Пожалуйста, укажите куда будет производиться вывод. 0 - консоль, 1 - файл.");
		vector<int> inpArray;
		if (input == 0)
		{
			inpArray = InputTwoNumbersFromConsole();
		}
		else
		{
			inpArray = InputTwoNumbersFromFile();
			needContinue = false;
		}
		if (inpArray.empty()) {
			break;
		}
		string outStr;
		int a[2]{ 7,7 };
		outStr = RunLaba2(inpArray, a);

		if (output == 0) {
			cout << outStr << endl;
		}
		else
		{
			ofstream outputFile;
			outputFile.open("output.txt");
			outputFile << outStr;
			outputFile.close();
		}
		if (needContinue)
		{
			int needRestart = SafeInput("Хотите повторить ввод исходных данных? Да - 0, нет - 1.");
			if (needRestart == 1)
			{
				needContinue = false;
			}
		}
	}
}

string RunLaba2(vector<int>& input,int egg[]) {
	string result;
	if (egg[0] == 7 && egg[1] == 7) {
		cout << "Поздравляю, вы открыли пасхалку!" << endl;
	}
	vector<int> firstDivisors = FindDivisors(abs(input[0]));
	vector<int> secondDivisors = FindDivisors(abs(input[1]));
	vector<int> commonDivisors = FindCommonElements(firstDivisors, secondDivisors);
	string negativeDivs = "";
	for (int& divisor : commonDivisors)
	{
		negativeDivs += "-" + to_string(divisor) + " ";
		result += to_string(divisor) + " ";
	}
	return negativeDivs + result;
}
