#include "Extensions.h"
#include "functions.h"

using namespace std;

int SafeInput(string text)
{
	while (true)
	{
		string inputStr = InputStr(text);
		int input;
		bool needStop = parse_int(inputStr, input);
		if (!needStop)
		{
			cout << "Введено неверное значение:" << inputStr << endl;
		}
		else if (input == 0 || input == 1)
		{
			return input;
		}
		else
		{
			cout << "Введено число, отличное от 0 или 1." << endl;
		}
	}
}

vector<double> InputArrayFromConsole()
{
	int fillArray = SafeInput("Пожалуйста, укажите как будет заполнен массив, 0 - вручную, 1 - случайно.");
	vector<double> array;

	if (fillArray == 0)
	{
		bool needStop = false;
		while (!needStop)
		{
			string inputStr;
			cout << "Введите значения массива через пробел: " << endl;
			cin.clear();

			getline(cin, inputStr);
			vector<string> strArray = split(inputStr, ' ');
			for (string strVal : strArray)
			{
				double val;
				needStop = parse_double(strVal, val);
				if (!needStop) {
					cout << "Введено неверное значение, попробуйте ещё раз." << endl;
					array.clear();
					break;
				}
				else
				{
					array.push_back(val);
				}
			}
		}
	}
	else
	{
		std::random_device random_dev;
		std::mt19937 generator(random_dev());
		std::uniform_int_distribution<int> distr(1, 10);
		//задаём размер массива
		int size = distr(generator);
		std::uniform_real_distribution<double> distr_real(-30, 10);
		for (int i = 0; i < size; ++i)
		{
			array.push_back(distr_real(generator));
		}
		cout << "Массив: " + ArrayToString(array) << endl;
	}
	return array;
}

vector<double> InputArrayFromFile()
{
	vector<double> array;
	// Открываем файл
	ifstream file("input.txt");
	// Если файл не открылся
	if (!file.is_open())
	{
		cout << "Не удалось открыть файл. Измените файл и повторите попытку." << endl;
		return array;
	}
	string inputStr;
	// Читаем файл
	while (getline(file, inputStr))
	{
		vector<string> strArray = split(inputStr, ' ');
		for (string& strVal : strArray)
		{
			double val;
			bool needStop = parse_double(strVal, val);
			if (!needStop)
			{
				cout << "Неверные входные данные. Измените файл и повторите попытку." << endl;
				array.clear();
				return array;
			}
			else
			{
				array.push_back(val);
			}
		}
	}
	if (array.empty()) {
		cout << "Неверные входные данные. Измените файл и повторите попытку." << endl;
		array.clear();
		return array;
	}

	return array;
}

//возвращает элементы массива, предшествующие первому отрицательному элементу массива
vector<double> FindElemsBeforeNegative(vector<double> values) {
	vector<double> result;
	for (double& val : values)
	{

		if (val >= 0) {
			result.push_back(val);
		}
		else
		{
			break;
		}
	}
	return result;
}

string FindArrayMulProgressive(vector<double> values) {
	string result;
	double mulHelper = 1;
	for (double& val : values)
	{
		mulHelper *= val;
		result += to_string(mulHelper) + " ";
	}
	return result;
}

double MulCloseElementsArray(vector<double> values) {
	double sum {0};
	double helper = 0;
	for (double& val : values)
	{
		sum += helper * val;
		helper = val;
	}
	sum += values[0] * values[(int)values.size() - 1];
	return sum;
}

double LastArrayElementSign(vector<double> values) {
	int size = values.size();
	return pow(-1, size) * values[size - 1];
}

double LastElemSumN(vector<double> values) {
	int size = values.size();
	return size + values[size - 1];
}

double FirstElemDiffLast(vector<double> values) {
	double first = values[0];
	double last = values[(int)values.size() - 1];
	return abs(first - last);
}

vector<int> InputTwoNumbersFromConsole()
{
	vector<int> array;
	bool needStop = false;
	while (!needStop)
	{
		string inputStr;
		cout << "Введите два числа через пробел: " << endl;
		cin.clear();

		getline(cin, inputStr);
		vector<string> strArray = split(inputStr, ' ');
		for (string& strVal : strArray)
		{
			int val;
			needStop = parse_int(strVal, val);
			if (!needStop) {
				cout << "Введено неверное значение, попробуйте ещё раз." << endl;
				array.clear();
				break;
			}
			else if(val == 0)
			{
				cout << "Введите значение отличное от 0." << endl;
				array.clear();
				needStop = false;
				break;
			}
			else
			{
				array.push_back(val);
			}
		}
		if (needStop && array.size() != 2) {
			cout << "Введите два числа." << endl;
			needStop = false;
			array.clear();
		}
	}
	return array;
}

vector<int> InputTwoNumbersFromFile()
{
	vector<int> array;
	// Открываем файл
	ifstream file("input.txt");
	// Если файл не открылся
	if (!file.is_open())
	{
		cout << "Не удалось открыть файл. Измените файл и повторите попытку." << endl;
		return array;
	}
	string inputStr;
	int countValues{ 0 };
	// Читаем файл
	while (getline(file, inputStr))
	{
		vector<string> strArray = split(inputStr, ' ');
		for (string& strVal : strArray)
		{
			int val;
			bool needStop = parse_int(strVal, val);
			if (!needStop || val == 0)
			{
				cout << "Неверные входные данные. Измените файл и повторите попытку." << endl;
				array.clear();
				return array;
			}
			else
			{
				if (countValues > 2) {
					cout << "Введено больше двух чисел." << endl;
					array.clear();
					return array;
				}
				array.push_back(val);
			}
		}
	}
	if (array.empty()) {
		cout << "Неверные входные данные. Измените файл и повторите попытку." << endl;
		array.clear();
		return array;
	}
	else if (array.size() != 2) {
		cout << "Во входном файле должны находиться два числа." << endl;
		array.clear();
		return array;
	}
	return array;
}

/////////////////////////////////////////////////////////////////// LABA 3/////////////////////////////////////

vector<vector<double>> InputMatrixFromConsole()
{
	vector<vector<double>> array;
	try
	{
		int matrixSize = SafeInputMore2("Введите порядок матрицы: ");
		int fillArray = SafeInput("Укажите как будет заполнена матрица, 0 - вручную, 1 - случайно.");

		if (fillArray == 0)
		{
			for (int i = 1; i <= matrixSize; i++)
			{
				bool needStop = false;
				vector<double> row;

				while (!needStop)
				{
					string inputStr;
					cout << "Введите " << matrixSize << " значения(-ий)" << i << "-й строки через пробел: " << endl;
					cin.clear();

					getline(cin, inputStr);
					vector<string> strArray = split(inputStr, ' ');
					if (strArray.size() != matrixSize) {
						cout << "Введено неверное количество значений." << endl;
						continue;
					}
					for (string& strVal : strArray)
					{
						double val;
						needStop = parse_double(strVal, val);
						if (!needStop) {
							cout << "Введено неверное значение, попробуйте ещё раз." << endl;
							row.clear();
							break;
						}
						else
						{
							row.push_back(val);
						}
					}
				}
				array.push_back(row);
			}
		}
		else
		{
			cout << "Матрица:" << endl;
			for (int i = 0; i < matrixSize; ++i)
			{
				vector<double> row;
				for (int a = 0; a < matrixSize; ++a)
				{
					std::random_device random_dev;
					std::mt19937 generator(random_dev());
					std::uniform_real_distribution<double> distr_real(-100, 100);
					row.push_back(distr_real(generator));
				}
				cout << ArrayToString(row) << endl;
				array.push_back(row);
			}
		}
	}
	catch (const std::exception& ex)
	{ 

	}
	return array;
}

bool InputMatrixFromFile(vector<vector<double>>& array)
{
	try
	{
		// Открываем файл
		ifstream file("input.txt");
		// Если файл не открылся
		if (!file.is_open())
		{
			cout << "Не удалось открыть файл. Измените файл и повторите попытку." << endl;
			return false;
		}
		string inputStr;
		int matrixSize;
		bool firstTime = true;
		// Читаем файл
		while (getline(file, inputStr))
		{
			if (firstTime) {
				bool needStop = parse_int(inputStr, matrixSize);
				if (!needStop)
				{
					cout << "Первая строка файла должна быть натуральным числом." << endl;
					return false;
				}
				else if (matrixSize < 2)
				{
					cout << "Первое число в файле должно быть >=2" << endl;
					return false;
				}
			}
			else {
				vector<double> row;
				vector<string> strArray = split(inputStr, ' ');
				if (strArray.size() != matrixSize) {
					cout << "Введено неверное количество значений." << endl;
					return false;
				}
				for (string& strVal : strArray)
				{
					double val;
					bool needStop = parse_double(strVal, val);
					if (!needStop)
					{
						cout << "Неверные входные данные. Измените файл и повторите попытку." << endl;
						return false;
					}
					else
					{
						row.push_back(val);
					}
				}
				if (row.empty()) {
					cout << "Неверные входные данные. Измените файл и повторите попытку." << endl;
					return false;
				}
				array.push_back(row);
			}
			firstTime = false;
		}
		if (array.empty()) {
			cout << "Входная матрица не может быть пустой." << endl;
			return false;
		}
		else if (array.size() != matrixSize) {
			cout << "Количество столбцов должно быть равно: " << matrixSize << endl;
			return false;
		}
	}
	catch (const std::exception&)
	{

	}
	return true;
}

bool IsAscending(vector<double>& input) {
	for (int i = 0; i < input.size() - 1; i++)
	{
		if (input[i + 1] <= input[i]) {
			return 0;
		}
	}
	return 1;
}

bool IsDescending(vector<double>& input) {
	for (int i = 0; i < input.size() - 1; i++)
	{
		if (input[i + 1] >= input[i]) {
			return 0;
		}
	}
	return 1;
}

int SafeInputMore2(string text)
{
	while (true)
	{
		string inputStr;
		int input;
		cout << text << endl;
		cin.clear();
		getline(cin, inputStr);
		bool needStop = parse_int(inputStr, input);
		if (!needStop)
		{
			cout << "Введено неверное значение:" << inputStr << endl;
		}
		else if (input >= 2)
		{
			return input;
		}
		else
		{
			cout << "Введено число, меньшее 2." << endl;
		}
	}
}

/////////////////////////////////////////////////////////////////// LABA 4/////////////////////////////////////
string InputStrFromConsole(string text)
{
	while (true)
	{
		string inputStr = InputStr(text);
		if (inputStr.empty())
		{
			cout << "Введена пустая строка." << endl;
		}
		else
		{
			return inputStr;
		}
	}
}

void InputStrFromFile(string& defaultPath, string& output)
{
	bool needContinue = true;
	while (needContinue)
	{
		string path = InputStr("Введите путь до входного файла: ");
		if (path.empty()) {
			path = defaultPath;
		}
		// Открываем файл
		ifstream file(path);
		// Если файл не открылся
		if (!file.is_open())
		{
			cout << "Не удалось открыть файл." << endl;
			continue;
		}
		string inputStr;
		// Читаем файл
		while (getline(file, inputStr))
		{
			output += inputStr;
		}
		file.close();
		needContinue = false;
	}
}

string InputStr(string text)
{
	string inputStr;
	cout << text << endl;
	cin.clear();
	getline(cin, inputStr);
	return inputStr;
}
//////////////////////////////////////////////////////// LABA 6 //////////////////////////////////////////////////////

int SafeInputLaba6(string text, vector<int> checkList)
{
	while (true)
	{
		string inputStr = InputStr(text);
		int input;
		bool needStop = parse_int(inputStr, input);
		if (!needStop)
		{
			cout << "Введено неверное значение." << endl;
		}
		else if (find(checkList.begin(), checkList.end(), input) != checkList.end())
		{
			return input;
		}
		else
		{
			cout << "Введено неверное значение." << endl;
		}
	}
}