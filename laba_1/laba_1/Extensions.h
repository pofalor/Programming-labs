#pragma once
#include <string>
#include <limits>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <math.h>
#include <cctype>
using namespace std;

vector<string> split(const string& txt, char ch);

bool parse_double(std::string in, double& res);

bool parse_int(std::string in, int& res);

double FindArraySum(vector<double>& values);

double FindArrayMul(vector<double>& values);

double FindArrayAvg(vector<double>& values);

//возвращает среднее геометрическое массива
double FindArrayGeometricAvg(vector<double>& values);

//умножает каждый элемент массива на 2 кроме первого и последнего
//и возвращает их сумму
double ArrayMul2(vector<double>& values);

bool AnyNegative(vector<double>& values);

string ArrayToString(vector<double>& values);

//находит все делители числа(1 и само число включены)
vector<int> FindDivisors(int inputVal);

//находит одинаковые элементы в массивах и возвращает массив этих одинаковых элементов
vector<int> FindCommonElements(vector<int>& firstDivisors, vector<int>& secondDivisors);

bool Contains(const char* arr, size_t len, const char& ch);