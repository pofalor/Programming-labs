#include "Extensions.h"
using namespace std;

vector<string> split(const string& txt, char ch)
{
    vector<string> strs;
    size_t pos = txt.find(ch);
    size_t initialPos = 0;

    // Decompose statement
    while (pos != string::npos) {
        strs.push_back(txt.substr(initialPos, pos - initialPos));
        initialPos = pos + 1;
        pos = txt.find(ch, initialPos);
    }
    // Add the last one
    strs.push_back(txt.substr(initialPos, min(pos, txt.size()) - initialPos + 1));
    return strs;
}

bool Contains(const char* arr, size_t len, const char& ch)
{
    bool result = false;
    // Iterate over the char array
    for (int i = 0; i < len; i++)
    {
        // Check if element at ith index in array
        // is equal to the given character
        if (arr[i] == ch)
        {
            // Match found
            result = true;
            break;
        }
    }
    return result;
}

bool parse_double(string in, double& res) {
    try
    {
        size_t read = 0;
        res = std::stod(in, &read);
        if (in.size() != read)
            return false;
    }
    catch (std::invalid_argument)
    {
        return false;
    }
    return true;
}

bool parse_int(string in, int& res) {
    try
    {
        if (in.find(",") != string::npos) {
            return false;
        }
        size_t read = 0;
        res = std::stod(in, &read);
        if (in.size() != read)
            return false;
    }
    catch (std::invalid_argument)
    {
        return false;
    }
    return true;
}


double FindArraySum(vector<double>& values) {
    double sum = 0;
    for (double& val : values)
    {
        sum += val;
    }
    return sum;
}

double FindArrayMul(vector<double>& values) {
    double mul = 1;
    for (double& val : values)
    {
        mul *= val;
    }
    return mul;
}

double FindArrayAvg(vector<double>& values) {
    double avg = 0;
    for (double& val : values)
    {
        avg += val;
    }
    return avg / values.size();
}

//возвращает среднее геометрическое массива
double FindArrayGeometricAvg(vector<double>& values) {
    return pow(FindArrayMul(values), 1.0 / values.size());
}

//умножает каждый элемент массива на 2 кроме первого и последнего
//и возвращает их сумму
double ArrayMul2(vector<double>& values) {
    double sum = 0;
    int sizeElem = values.size() - 1;
    for (int i = 0; i <= sizeElem; i++)
    {
        if (i == 0)
        {
            sum += values[i];
        }
        else if (i == sizeElem) {
            sum += values[i];
        }
        else
        {
            sum += values[i] * 2;
        }
    }
    return sum;
}

bool AnyNegative(vector<double>& values) {
    for (int i = 0; i < values.size(); i++)
    {
        if (values[i] < 0)
            return true;
    }
    return false;
}

string ArrayToString(vector<double>& values) {
    string result;

    for (double& val : values)
    {
        result += to_string(val) + " ";
    }
    return result;
}

vector<int> FindDivisors(int inputVal) {
    vector<int> result;
    for (int i = 1; i <= inputVal / 2; i++)
    {
        if (inputVal % i == 0)
        {
            result.push_back(i);
        }
    }
    result.push_back(inputVal);
    return result;
}

vector<int> FindCommonElements(vector<int>& firstDivisors, vector<int>& secondDivisors) {
    vector<int> result;
    for (int& first : firstDivisors)
    {
        for (int& second : secondDivisors) 
        {
            if (first == second) {
                result.push_back(first);
            }
        }
    }
    return result;
}