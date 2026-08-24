#include "Laba6.h"
#include "functions.h"
#include "Extensions.h"
#include <windows.h>
#include "List.h"
#include "Constants.h"
using namespace std;

void Laba6() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    List list; // инициализация списка
    bool exit = false; // сигнал к окончанию работы программы
    list.List_input(); // заполнение списка данными из файла
    while (!exit) // основной цикл программы
    {
        switch (SafeInputLaba6(Laba6StartText, Laba6StartArray)) // работа пользователя с функционалом программы
        {
        case 1: // поиск элемента
            list.Search();
            break;
        case 2: // если печать данных в отсортированном виде
            list.Sort_data();
            break;
        case 3: // если сброс значений по умолчанию
            list.Set_default();
            break;
            //case 4: // печать всех элементов
            //    list.Show();
            //    break;
        case 4: // если прекращение работы программы
            exit = true;
            break;
        }
    }
}