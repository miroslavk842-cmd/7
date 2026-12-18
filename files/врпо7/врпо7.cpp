#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>

using namespace std;

// --- БАЗОВЫЕ КЛАССЫ (из ЛР 6) ---

class Person {
protected:
    string FirstName, LastName, MiddleName;
public:
    Person(string lastName = "", string firstName = "", string middleName = "")
        : LastName(lastName), FirstName(firstName), MiddleName(middleName) {
    }

    string GetFIO() const {
        return LastName + " " + FirstName + " " + MiddleName;
    }
};

class Client : public Person {
public:
    string Phone;
    Client(string lastName = "", string firstName = "", string middleName = "", string phone = "")
        : Person(lastName, firstName, middleName), Phone(phone) {
    }

    string Info() const {
        return GetFIO() + ", тел.: " + Phone;
    }
};

class Administrator : public Person {
public:
    string Position;
    Administrator(string lastName = "", string firstName = "", string middleName = "", string position = "")
        : Person(lastName, firstName, middleName), Position(position) {
    }

    string About() const {
        return GetFIO() + ", должность: " + Position;
    }
};

class Dish {
public:
    string Name;
    string Category;
    double Price;
    Dish(string name = "", string category = "", double price = 0.0)
        : Name(name), Category(category), Price(price) {
    }

    string Info() const {
        return Name + " (" + Category + ") - " + to_string(Price) + " руб.";
    }
};

class Menu {
protected:
    string Title;
    vector<Dish> Dishes;
public:
    Menu(string title = "Меню") : Title(title) {}

    void Add(const Dish& dish) { Dishes.push_back(dish); }
    void Erase(int item) {
        if (item >= 1 && item <= Dishes.size()) Dishes.erase(Dishes.begin() + item - 1);
    }
    void Clear() { Dishes.clear(); }
    int GetCount() const { return Dishes.size(); }
    Dish GetDish(int item) const { return Dishes[item - 1]; }

    void Print() const {
        if (!Dishes.empty()) {
            cout << "----------------------------------------" << endl;
            cout << Title << endl;
            cout << "№ п/п | Блюдо (категория) - цена" << endl;
            for (size_t i = 0; i < Dishes.size(); ++i) {
                cout << (i + 1) << " | " << Dishes[i].Info() << endl;
            }
            cout << "----------------------------------------" << endl;
        }
        else {
            cout << "Меню пусто!" << endl;
        }
    }
};

// --- КЛАССЫ ДЛЯ ЛР 7 (Заказ и Счет) ---

class Order {
public:
    Client client;
    Administrator admin;
    bool IsConfirmed;
    bool IsSentToKitchen;
    vector<Dish> Dishes;

    Order(Client c = Client()) : client(c), IsConfirmed(false), IsSentToKitchen(false) {}

    void Add(const Dish& dish) { Dishes.push_back(dish); }
    void Erase(int item) {
        if (item >= 1 && item <= Dishes.size()) Dishes.erase(Dishes.begin() + item - 1);
    }
    void Clear() { Dishes.clear(); }
    int GetCount() const { return Dishes.size(); }

    double GetTotal() const {
        double total = 0;
        for (const auto& dish : Dishes) total += dish.Price;
        return total;
    }

    void Confirm(const Administrator& a) {
        if (Dishes.empty()) throw invalid_argument("Нельзя подтвердить пустой заказ!");
        admin = a;
        IsConfirmed = true;
    }

    void SendToKitchen() {
        if (!IsConfirmed) throw invalid_argument("Заказ не подтвержден администратором!");
        IsSentToKitchen = true;
    }

    void Print() const {
        if (!Dishes.empty()) {
            cout << "----------------------------------------" << endl;
            cout << "Заказ" << endl;
            cout << "Клиент: " << client.Info() << endl;
            cout << "№ п/п | Блюдо (категория) - цена" << endl;
            for (size_t i = 0; i < Dishes.size(); ++i) {
                cout << (i + 1) << " | " << Dishes[i].Info() << endl;
            }
            cout << "Итого: " << GetTotal() << " руб." << endl;
            cout << "----------------------------------------" << endl;
        }
        else {
            cout << "Заказ пуст!" << endl;
        }
    }
};

class Bill {
public:
    Order order;
    Administrator admin;
    string DateOfIssue;
    bool IsPaid;

    Bill(const Order& o, const Administrator& a, string date = "") : order(o), admin(a), DateOfIssue(date), IsPaid(false) {
        if (!o.IsSentToKitchen) throw invalid_argument("Счет можно выставить только по заказу, отправленному на кухню!");
    }

    double GetAmount() const { return order.GetTotal(); }

    void Pay(const Client& c) {
        if (IsPaid) throw invalid_argument("Счет уже оплачен!");
        if (c.GetFIO() != order.client.GetFIO()) throw invalid_argument("Счет может оплатить только клиент, сделавший заказ!");
        IsPaid = true;
    }

    void Print() const {
        cout << "----------------------------------------" << endl;
        cout << "Счет от " << DateOfIssue << endl;
        cout << "Клиент: " << order.client.GetFIO() << endl;
        cout << "Выставил: " << admin.About() << endl;
        cout << "К оплате: " << GetAmount() << " руб." << endl;
        cout << "Статус: " << (IsPaid ? "оплачен" : "не оплачен") << endl;
        cout << "----------------------------------------" << endl;
    }
};

// --- ИНТЕРАКТИВНОЕ МЕНЮ (ЛР 7) ---

void ClearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    system("chcp 65001 > nul"); // Установка кодировки UTF-8 для Windows
    setlocale(LC_ALL, "Russian");

    cout << "Приложение для управления рестораном\n" << endl;

    // 1. Создание Администратора и Меню
    string aLastName, aFirstName, aMiddleName, aPosition;
    cout << "Введите фамилию администратора: "; getline(cin, aLastName);
    cout << "Введите имя администратора: "; getline(cin, aFirstName);
    cout << "Введите отчество администратора: "; getline(cin, aMiddleName);
    cout << "Введите должность администратора: "; getline(cin, aPosition);
    Administrator admin(aLastName, aFirstName, aMiddleName, aPosition);

    Menu menu("Основное меню");
    cout << "Меню создано!\nНажмите \"Ввод\" для продолжения...";
    cin.get();

    // Переменные для текущего сеанса
    Client currentClient;
    Order currentOrder;

    int selectItem = 0;

    // Главный цикл программы (как в Листинге 7.5)
    while (selectItem != 6) {
        cout << "\nВыберите действие для совершения операции:" << endl;
        cout << "1 - Управление меню (Добавить/Очистить)" << endl;
        cout << "2 - Внести заказ (Выбрать блюдо)" << endl;
        cout << "3 - Подтвердить заказ и отправить на кухню" << endl;
        cout << "4 - Выставить счет и оплатить" << endl;
        cout << "5 - Отобразить текущий заказ" << endl;
        cout << "6 - Выход" << endl;
        cout << "> ";

        string input;
        getline(cin, input);

        try {
            selectItem = stoi(input);
        }
        catch (...) {
            selectItem = 0;
        }

        switch (selectItem) {
        case 1: {
            cout << "1 - Добавить блюдо в меню\n2 - Очистить меню\n3 - Показать меню\n> ";
            string subChoice;
            getline(cin, subChoice);
            if (subChoice == "1") {
                string name, category; double price;
                cout << "Название блюда: "; getline(cin, name);
                cout << "Категория: "; getline(cin, category);
                cout << "Цена: "; cin >> price; ClearInput();
                menu.Add(Dish(name, category, price));
                cout << "Блюдо добавлено!" << endl;
            }
            else if (subChoice == "2") {
                menu.Clear();
                cout << "Меню очищено!" << endl;
            }
            else if (subChoice == "3") {
                menu.Print();
            }
            break;
        }
        case 2: {
            if (menu.GetCount() == 0) {
                cout << "Сначала добавьте блюда в меню (пункт 1)!" << endl;
                break;
            }
            menu.Print();
            cout << "Введите номер блюда для добавления в заказ: ";
            string numStr; getline(cin, numStr);
            try {
                int num = stoi(numStr);
                currentOrder.Add(menu.GetDish(num));
                cout << "Блюдо добавлено в заказ!" << endl;
            }
            catch (...) {
                cout << "Ошибка ввода номера!" << endl;
            }
            break;
        }
        case 3: {
            if (currentOrder.GetCount() == 0) {
                cout << "Заказ пуст!" << endl;
                break;
            }
            // Если клиент еще не введен, запрашиваем
            if (currentClient.GetFIO() == "  ") {
                string cLast, cFirst, cMid, cPhone;
                cout << "Введите ФИО клиента для оформления заказа:" << endl;
                cout << "Фамилия: "; getline(cin, cLast);
                cout << "Имя: "; getline(cin, cFirst);
                cout << "Отчество: "; getline(cin, cMid);
                cout << "Телефон: "; getline(cin, cPhone);
                currentClient = Client(cLast, cFirst, cMid, cPhone);
                currentOrder.client = currentClient;
            }

            try {
                currentOrder.Confirm(admin);
                currentOrder.SendToKitchen();
                cout << "Заказ подтвержден и отправлен на кухню!" << endl;
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
            break;
        }
        case 4: {
            if (!currentOrder.IsSentToKitchen) {
                cout << "Сначала подтвердите и отправьте заказ на кухню (пункт 3)!" << endl;
                break;
            }
            try {
                Bill bill(currentOrder, admin, "01.01.2026");
                bill.Print();
                cout << "Оплатить счет? (1 - да, 0 - нет): ";
                string payChoice; getline(cin, payChoice);
                if (payChoice == "1") {
                    bill.Pay(currentClient);
                    cout << "Счет успешно оплачен!" << endl;
                }
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
            break;
        }
        case 5: {
            currentOrder.Print();
            break;
        }
        case 6:
            cout << "Выход из программы..." << endl;
            break;
        default:
            cout << "Неверный пункт меню." << endl;
            break;
        }
    }

    return 0;
}