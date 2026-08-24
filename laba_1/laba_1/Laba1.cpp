#include "Laba1.h"
#include "functions.h"
#include "Extensions.h"
using namespace std;


string RunLaba1(vector<double> input, int egg[]) {

	string result;

	if (egg[0] == 7 && egg[1] == 7) {
		cout << "Поздравляю, вы открыли пасхалку!" << endl;
	}
	if (!AnyNegative(input)) {
		return "В массиве отсутствуют отрицательные числа. Добавьте отрицательное число и повторите попытку.";
	}
	if (input[0] <= 0) {
		return "В массиве первый элемент равен 0. Измените входные данные и повторите попытку";
	}
	vector<double> inpArray = FindElemsBeforeNegative(input);
	if (inpArray.empty())
	{
		return "В массиве отустствуют элементы, предшествующие отрицательному.";
	}
	double sum = FindArraySum(inpArray);
	double mul = FindArrayMul(inpArray);
	double avg = FindArrayAvg(inpArray);
	double avgGeometric = FindArrayGeometricAvg(inpArray);
	string arrayMulProgressive = FindArrayMulProgressive(inpArray);
	double arrayMul2 = ArrayMul2(inpArray);
	double sumCloseElements = MulCloseElementsArray(inpArray);
	double lastElementSign = LastArrayElementSign(inpArray);
	double lastElemSumN = LastElemSumN(inpArray);
	double firstElemDiffLast = FirstElemDiffLast(inpArray);

	result = "a) " + to_string(sum) + "\r\n"
		+ "б) " + to_string(mul) + "\r\n"
		+ "в) " + to_string(avg) + "\r\n"
		+ "г) " + to_string(avgGeometric) + "\r\n"
		+ "д) " + arrayMulProgressive + "\r\n"
		+ "е) " + to_string(arrayMul2) + "\r\n"
		+ "ж) " + to_string(sumCloseElements) + "\r\n"
		+ "з) " + to_string(lastElementSign) + "\r\n"
		+ "и) " + to_string(lastElemSumN) + "\r\n"
		+ "к) " + to_string(firstElemDiffLast);
	return result;
}

void Laba1() {
	setlocale(LC_ALL, "Russian");
	bool needContinue = true;

	while (needContinue)
	{
		int input = SafeInput("Пожалуйста, укажите откуда будет производиться ввод. 0 - консоль, 1 - файл.");
		int output = SafeInput("Пожалуйста, укажите куда будет производиться вывод. 0 - консоль, 1 - файл.");
		vector<double> inpArray;
		if (input == 0)
		{
			inpArray = InputArrayFromConsole();
		}
		else
		{
			inpArray = InputArrayFromFile();
			needContinue = false;
		}
		if (inpArray.empty()) {
			break;
		}
		string outStr;
		int a[2]{ 6,7 };
		outStr = RunLaba1(inpArray, a);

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

