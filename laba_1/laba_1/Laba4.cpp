#include "Laba4.h"
#include "functions.h"
#include "Extensions.h"
using namespace std;

void Laba4() {
	setlocale(LC_ALL, "Russian");
	system("chcp 1251>nul");
	bool needContinue = true;
	string inputPath = "F:\\Projects\\vs\\laba_1\\laba_1\\input.txt";
	string outputPath = "F:\\Projects\\vs\\laba_1\\laba_1\\output.txt";

	while (needContinue)
	{
		int input = SafeInput("Укажите откуда будет производиться ввод. 0 - консоль, 1 - файл.");
		int output = SafeInput("Укажите куда будет производиться вывод. 0 - консоль, 1 - файл.");
		
		string inputStr;
		if (input == 0)
		{
			inputStr = InputStrFromConsole("Введите строку: ");
		}
		else
		{
			InputStrFromFile(inputPath, inputStr);
			needContinue = false;
		}

		string outStr = RunLaba4(inputStr);

		if (output == 0) {
			cout << outStr << endl;
		}
		else
		{
			bool needOutput = true;
			while (needOutput) 
			{
				ofstream outputFile;
				string path = InputStr("Введите путь до выходного файла: ");
				if (path.empty()) {
					path = outputPath;
				}
				outputFile.open(path);
				if (!outputFile.is_open()) {
					cout << "Не удалось найти файл." << endl;
					continue;
				}
				outputFile << outStr;
				outputFile.close();
				needOutput = false;
			}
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

string RunLaba4(string& input) {

	input.erase(0, input.find_first_not_of(' '));
	input.erase(input.find_last_not_of(' ') + 1);
	int spaces = 0;
	string result;

	for (auto& tr : input) {
		if (tr == ' ') {
			spaces++;
			if (spaces > 1) continue;
		}
		else {
			spaces = 0;
		}
		result += tr;
	}
	return result;
}

