#pragma once
#include <string>
#include <iostream>
#include <limits>
#include <sstream>
#include <random>
#include <vector>
#include <cstring>
#include <bitset>
#include <exception>
#include <stdexcept>
#include <fstream>
using namespace std;

int SafeInput(string text);

vector<double> InputArrayFromConsole();

vector<double> InputArrayFromFile();

//возвращает элементы массива, предшествующие первому 
//отрицательному элементу массива
vector<double> FindElemsBeforeNegative(vector<double> values);

string FindArrayMulProgressive(vector<double> values);

double MulCloseElementsArray(vector<double> values);

double LastArrayElementSign(vector<double> values);

double LastElemSumN(vector<double> values);

double FirstElemDiffLast(vector<double> values);

vector<int> InputTwoNumbersFromConsole();

vector<int> InputTwoNumbersFromFile();

vector<vector<double>> InputMatrixFromConsole();

bool InputMatrixFromFile(vector<vector<double>>& array);

bool IsAscending(vector<double>& values);

bool IsDescending(vector<double>& values);

int SafeInputMore2(string text);

string InputStrFromConsole(string text);

void InputStrFromFile(string& defaultPath, string& output);

string InputStr(string text);

int SafeInputLaba6(string text, vector<int> checkList);