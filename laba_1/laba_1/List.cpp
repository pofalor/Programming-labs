#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <algorithm>
#include <regex>

#include "List.h"

using namespace std;

List::List() {
    first = nullptr;
    last = nullptr;
    Size = 0;
}

List::~List() {
    Node* temp;
    ofstream f("./list.txt");
    if (f.is_open()) {
        if (first != nullptr) {
            temp = first;
            for (int i = 0; i < Size; i++) {
                f << temp->surname + ";" + temp->name + ";" + temp->lastname + ";" + temp->age + ";" + temp->family_status << endl;
                temp = temp->pNext;
            }
            cout << "Данные успешно загружены в файл." << endl;
        }
        else {
            cout << "Список пуст, нечего записывать" << endl;
            f << "Здесь были бы ваши данные, если бы они в принципе были." << endl;
        }
        f.close();
    }
    else {
        cout << "Не удалось записать данные в файл" << endl;
    }

    while (Size) { // освобождаем память, очищаем список
        pop_front();
    }
}

void List::Add_Data(vector<string>& data) { // метод добавления данных в наш список
    Node* add = new Node; // создаём новый элемент-структуру
    add->surname = data[0]; data[0] = "";
    add->name = data[1]; data[1] = "";
    add->lastname = data[2];  data[2] = "";
    add->age = data[3];  data[3] = "";
    add->family_status = data[4];  data[4] = "";

    if (first == nullptr) { // если список пуст, создаём элемент, first и last заполняем этим элементом
        first = add;
        last = add;
    }
    else { // иначе добавляем элемент в конец, связываем предыдущий элемент с ним, добавленный элемент становится последним
        last->pNext = add;
        last = add;
    }
    Size++;
}


void List::Search() {
    int inputVal = SafeInputLaba6(Laba6SortText, Laba6SortArray);
    string str = InputStrFromConsole("Введите значение поля: ");

    Node* temp;
    temp = first;
    bool founded = false;
    string *now_str{};
    for (int i = 0; i < Size; i++) {
        switch (inputVal) {
        case 1:
            now_str = &temp->surname;
            break;
        case 2:
            now_str = &temp->name;
            break;
        case 3:
            now_str = &temp->lastname;
            break;
        case 4:
            now_str = &temp->age;
            break;
        case 5:
            now_str = &temp->family_status;
            break;
        }
        if (str == *now_str) {
            cout << setiosflags(ios::left);
            cout << setw(15) << temp->surname << setw(15) << temp->name << setw(15) << temp->lastname << setw(15) << temp->age << setw(15) << temp->family_status << endl;
            founded = true;
        }
        temp = temp->pNext;
    }
    if (!founded) {
        cout << "По заданному значению поля ничего не найдено." << endl;
    }
    return;
}


void List::List_input() { // метод, объединяющая вспомогательные методы для записи всех элементов из файла в список
    ifstream f("./list.txt");
    if (f.is_open()) {
        string str; // буферная строка, получаемая из файла
        while (!f.eof()) {
            getline(f, str); // получаем строку из файла
            if (str == "") continue; // пропускаем пустые строки

            vector<string> data = split(str, ';'); // разделяем строку по полям нашей структуры
            Add_Data(data); // записываем данные в соответствующие поля
        }
        f.close(); // обязательно закрываем файл после работы  с ним
    }
    else {
        cout << "Не удалось загрузить список" << endl;
        exit(-1);
    }
}

void List::Show() {  // метод печати списка в консоль
    if (first != nullptr) {
        Node* temp = first; // временный элемент-структуры для итерации
        cout << setiosflags(ios::left);
        cout << setw(15) << "Фамилия" << setw(15) << "Имя" << setw(15) << "Отчество" << setw(15) << "Возраст" << setw(15) << "Семейное_положение" << endl;
        for (int i = 0; i < Size; i++) {
            cout << setw(15) << temp->surname << setw(15) << temp->name << setw(15) << temp->lastname << setw(15) << temp->age << setw(15) << temp->family_status << endl;
            temp = temp->pNext;
        }
    }
    else {
        cout << "Здесь были бы ваши данные, если бы они в принципе были" << endl;
    }
}

void List::pop_front() { // метод удаления первого элемента из списка
    Node* temp = first;
    first = first->pNext; // переопределяем голову на следующий элемент
    delete temp; // удаляем первый элемент
    Size--; // уменьшаем переменную, отвечающую за размер нашего списка
}

void List::Set_default() { // функция сброса значения всех полей всех элементов списка по умолчанию на Nod Defined (ND)
    Node* temp = first; // временный элемент для итерации
    for (int i = 0; i < Size; i++) { // итерация по списку, переопределние значений на ND
        temp->surname = "SurName";
        temp->name = "FirstName";
        temp->lastname = "LastName";
        temp->age = "0";
        temp->family_status = "ND";
        temp = temp->pNext;
    }
    cout << "Значения сброшены по умолчанию" << endl;
}

void List::Sort_data() { // метод печати данных в отсортированном виде, сам список при этом не сортируется
    short unsigned int how = SafeInput("Как будем сортировать?\n0 - по возрастанию, 1 - по убыванию\nОжидание пользовательского ввода: ");
    // определяем, по какому полю будем сортировать, с обработкой ошибок пользовательского ввода
    short unsigned int what = SafeInputLaba6(Laba6FindText, Laba6SortArray);
    Node* arr = new Node[Size]; // создаём массив элементов для дальнейшего использования метода сортировки из algorythm
    Node* temp = first;

    for (int i = 0; i < Size; i++) {
        arr[i] = *temp;
        temp = temp->pNext;
    }

    switch (what) {
    case 1:
        sort(arr, arr + Size, [](Node& d1, Node& d2) {return d1.surname < d2.surname; });
        break;
    case 2:
        sort(arr, arr + Size, [](Node& d1, Node& d2) {return d1.name < d2.name; });
        break;
    case 3:
        sort(arr, arr + Size, [](Node& d1, Node& d2) {return d1.lastname < d2.lastname; });
        break;
    case 4:
        sort(arr, arr + Size, [](Node& d1, Node& d2) {return stoi(d1.age) < stoi(d2.age); });
        break;
    case 5:
        sort(arr, arr + Size, [](Node& d1, Node& d2) {return d1.family_status < d2.family_status; });
        break;
    }

    cout << "Отсортированные данные" << endl; // кастомизация вывода отсортированных данных
    cout << setiosflags(ios::left);
    cout << setw(15) << "Фамилия" << setw(15) << "Имя" << setw(15) << "Отчество" << setw(15) << "Возраст" << setw(15) << "Семейное положение" << endl;

    if (how == 0) { // если пользователь указал сортировку по возрастанию, выводим значения по возрастанию
        for (int i = 0; i < Size; i++) { // итерируемся по отсортированному массиву и выводим значения
            cout << setw(15) << arr[i].surname << setw(15) << arr[i].name << setw(15) << arr[i].lastname << setw(15) << arr[i].age << setw(15) << arr[i].family_status << endl;
        }
    }
    else { // если пользователь указал сортировку по убыванию, выводим значения по убыванию
        for (int i = Size - 1, j = 1; i >= 0; i--, j++) { // итерируемся по отсортированному массиву и выводим значения
            cout << setw(15) << arr[i].surname << setw(15) << arr[i].name << setw(15) << arr[i].lastname << setw(15) << arr[i].age << setw(15) << arr[i].family_status << endl;
        }
    }
    delete[] arr; // освобождаем память после печати всех значений
}