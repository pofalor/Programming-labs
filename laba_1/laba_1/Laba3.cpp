#include "Laba3.h"
#include "functions.h"
#include "Extensions.h"
using namespace std;

void Laba3() {
	setlocale(LC_ALL, "Russian");
	bool needContinue = true;

	while (needContinue)
	{
		int input = SafeInput("Пожалуйста, укажите откуда будет производиться ввод. 0 - консоль, 1 - файл.");
		int output = SafeInput("Пожалуйста, укажите куда будет производиться вывод. 0 - консоль, 1 - файл.");

		vector<vector<double>> inpArray;
		if (input == 0)
		{
			inpArray = InputMatrixFromConsole();
		}
		else
		{
			bool success = InputMatrixFromFile(inpArray);
			needContinue = false;
			if (!success) {
				break;
			}
		}

		string outStr;
		outStr = RunLaba3(inpArray);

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

string RunLaba3(vector<vector<double>>& input) {

	string resultA;
	string resultB{};
	for (vector<double>& in : input)
	{
		int resA = IsAscending(in) ? 1 : 0;
		int resB = (IsDescending(in) || IsAscending(in)) ? 1 : 0;
		resultA += to_string(resA);
		resultB += to_string(resB);
	}
	string result = "a) " + resultA + "\n" + "б) " + resultB;
	
	return result;
}
