#include "Laba5.h"
#include "functions.h"
#include "Extensions.h"
using namespace std;

void Laba5(int& argc, char *argv[]) {
	setlocale(LC_ALL, "Russian");
	system("chcp 1251>nul");

	if (argc != 3) {
		cout << "¬ведите число аргументов, равное 3." << endl;
		return;
	}
	int base = 10; 
	char* end = nullptr;
	unsigned long long firstVal, secondVal;
	try
	{

		firstVal = strtoull((*(argv + 1)), &end, base);
		if (*end != '\0') {
			cout << "ѕервый аргумент не €вл€етс€ натуральным числом." << endl;
			return;
		}
		if (errno == ERANGE)
		{
			errno = 0;
			cout << "ѕервый аргумент выходит за пределы допустимых значений." << endl;
			return;
		}

		secondVal = strtoull((*(argv + 2)), &end, base);
		if (*end != '\0') {
			cout << "¬торой аргумент не €вл€етс€ натуральным числом." << endl;
			return;
		}
		if (errno == ERANGE)
		{
			errno = 0;
			cout << "¬торой аргумент выходит за пределы допустимых значений." << endl;
			return;
		}
		//ѕроверка что число не отрицательное
		size_t len = argc - 1;
		char symbol = '-';
		if (Contains(*(argv + 1), len, symbol)) {
			cout << "¬ведите неотрицательное число." << endl;
			return;
		}
	}
	catch (const std::exception&)
	{
		cout << "јргументы принимают недопустимые значени€." << endl;
		return;
	}
	
	bitset<64> firstBit{ firstVal };
	bitset<64> secondBit{ secondVal };

	if (firstBit.count() > secondBit.count()) {
		cout << "¬ первом числе больше единиц." << endl;
	}
	else if(secondBit.count() > firstBit.count())
	{
		cout << "¬о втором числе больше единиц." << endl;
	}
	else
	{
		cout << "ќдинаковое количество единиц." << endl;
	}
}