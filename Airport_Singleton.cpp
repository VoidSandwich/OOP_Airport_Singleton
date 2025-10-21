#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <clocale>
#include <algorithm>
#include <windows.h>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <cctype>

using namespace std;

enum FlightClass {
    ECONOMY = 1,
    BUSINESS,
    FIRST
};

// ---------- Классы ----------

// Класс 1: Пассажир
class Passenger {
private:
    string fullName;
    string passportData; // формат "SSSS NNNNNN"
public:
    Passenger(const string& name, const string& passport)
        : fullName(name), passportData(passport) {
    }

    ~Passenger() {}

    string getFullName() const { return fullName; }
    string getPassportData() const { return passportData; }
};

// Класс 2: Тариф
class Tariff {
private:
    string destination;
    double price;
    FlightClass fClass;
public:
    Tariff(const string& dest, double p, FlightClass fc)
        : destination(dest), price(p), fClass(fc) {
    }

    ~Tariff() {}

    string getDestination() const { return destination; }
    double getPrice() const { return price; }
    FlightClass getClass() const { return fClass; }

    string getClassString() const {
        switch (fClass) {
        case ECONOMY: return "Эконом";
        case BUSINESS: return "Бизнес";
        case FIRST: return "Первый";
        default: return "Неизвестно";
        }
    }
};

// Класс 3: Билет
class Ticket {
private:
    Passenger passenger;
    Tariff tariff;
public:
    Ticket(const Passenger& p, const Tariff& t) : passenger(p), tariff(t) {}
    ~Ticket() {}

    double getPrice() const { return tariff.getPrice(); }
    string getPassengerPassport() const { return passenger.getPassportData(); }
    string getPassengerName() const { return passenger.getFullName(); }
    string getTariffInfo() const {
        return tariff.getDestination() + " (" + tariff.getClassString() + ")";
    }
};

// Класс 4: Касса Аэропорта (Singleton)
class TicketOffice {
private:
    static TicketOffice* instance;
    vector<Tariff> tariffs;
    vector<Ticket> soldTickets;

    TicketOffice() {}

public:
    TicketOffice(const TicketOffice&) = delete;
    TicketOffice& operator=(const TicketOffice&) = delete;

    ~TicketOffice() {}

    static TicketOffice* getInstance() {
        if (instance == nullptr) {
            instance = new TicketOffice();
        }
        return instance;
    }

    static void cleanup() {
        delete instance;
        instance = nullptr;
    }

    void addTariff(const Tariff& t) {
        tariffs.push_back(t);
    }

    bool removeTariff(int index) {
        if (index < 0 || index >= static_cast<int>(tariffs.size())) return false;
        tariffs.erase(tariffs.begin() + index);
        return true;
    }

    const vector<Tariff>& getTariffs() const { return tariffs; }

    bool sellTicket(const Passenger& p, int tariffIndex) {
        if (tariffIndex < 0 || tariffIndex >= static_cast<int>(tariffs.size())) return false;
        Ticket newTicket(p, tariffs[tariffIndex]);
        soldTickets.push_back(newTicket);
        return true;
    }

    double calculateTotalForPassenger(const string& passport) {
        double total = 0.0;
        for (const auto& t : soldTickets) {
            if (t.getPassengerPassport() == passport) total += t.getPrice();
        }
        return total;
    }

    double calculateTotalRevenue() {
        double total = 0.0;
        for (const auto& t : soldTickets) total += t.getPrice();
        return total;
    }

    void showSoldTickets() {
        cout << "\n--- Проданные билеты ---" << endl;
        if (soldTickets.empty()) {
            cout << "Билеты еще не проданы." << endl;
            return;
        }
        for (size_t i = 0; i < soldTickets.size(); ++i) {
            cout << i + 1 << ". " << soldTickets[i].getPassengerName()
                << " (Паспорт: " << soldTickets[i].getPassengerPassport() << ")"
                << " -> " << soldTickets[i].getTariffInfo()
                << " [Цена: " << formatPrice(soldTickets[i].getPrice()) << "]" << endl;
        }
    }

    // Вспомогательная функция для форматирования цен
    static string formatPrice(double p) {
        std::ostringstream oss;
        double intpart;
        if (std::modf(p, &intpart) == 0.0) {
            // целое число
            oss << static_cast<long long>(intpart);
        }
        else {
            oss << fixed << setprecision(2) << p;
        }
        return oss.str();
    }
};

// инициализация статического поля
TicketOffice* TicketOffice::instance = nullptr;

// ---------- Функции ввода/валидации ----------

string getStringInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) {
            cout << "Ошибка потока ввода." << endl;
            exit(1);
        }
        // обрезать пробелы по краям
        auto first = input.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            cout << "Ошибка: Ввод не может быть пустым. Попробуйте снова." << endl;
            continue;
        }
        auto last = input.find_last_not_of(" \t\r\n");
        string trimmed = input.substr(first, last - first + 1);
        if (!trimmed.empty()) return trimmed;
        cout << "Ошибка: Ввод не может быть пустым. Попробуйте снова." << endl;
    }
}

bool isLettersAndSpaces(const string& s) {
    for (unsigned char ch : s) {
        if (ch == ' ') continue;
        if (!isalpha(ch)) return false;
    }
    return true;
}

string getNameInput(const string& prompt) {
    while (true) {
        string s = getStringInput(prompt);
        if (isLettersAndSpaces(s)) return s;
        cout << "Ошибка: Используйте только буквы и пробелы. Попробуйте снова." << endl;
    }
}

bool isDigitsOnly(const string& s) {
    if (s.empty()) return false;
    for (unsigned char ch : s) {
        if (!isdigit(ch)) return false;
    }
    return true;
}

string getPassportSeries() {
    while (true) {
        string s = getStringInput("Введите серию паспорта (4 цифры): ");
        if (s.size() == 4 && isDigitsOnly(s)) return s;
        cout << "Ошибка: серия должна содержать ровно 4 цифры. Попробуйте снова." << endl;
    }
}

string getPassportNumber() {
    while (true) {
        string s = getStringInput("Введите номер паспорта (6 цифр): ");
        if (s.size() == 6 && isDigitsOnly(s)) return s;
        cout << "Ошибка: номер должен содержать ровно 6 цифр. Попробуйте снова." << endl;
    }
}

// getDoubleInput с проверкой диапазона [min, max]
double getDoubleInput(const string& prompt, double minVal = 0.000001, double maxVal = 1e18) {
    string line;
    double value;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            cout << "Ошибка потока ввода." << endl;
            exit(1);
        }
        if (line.empty()) {
            cout << "Ошибка: Ввод не может быть пустым." << endl;
            continue;
        }
        try {
            size_t pos;
            value = stod(line, &pos);
            if (pos != line.length()) {
                cout << "Ошибка: Введите число (без лишних символов)." << endl;
                continue;
            }
            if (value < minVal) {
                cout << "Ошибка: Введите число не меньше " << minVal << "." << endl;
                continue;
            }
            if (value > maxVal) {
                cout << "Ошибка: Значение не должно превышать " << fixed << setprecision(0) << maxVal << "." << endl;
                continue;
            }
            return value;
        }
        catch (const invalid_argument&) {
            cout << "Ошибка: Ввод не является числом." << endl;
        }
        catch (const out_of_range&) {
            cout << "Ошибка: Число слишком большое или слишком маленькое." << endl;
        }
    }
}

int getIntInput(const string& prompt, int min, int max) {
    string line;
    int value;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            cout << "Ошибка потока ввода." << endl;
            exit(1);
        }
        if (line.empty()) {
            cout << "Ошибка: Ввод не может быть пустым." << endl;
            continue;
        }
        try {
            size_t pos;
            value = stoi(line, &pos);
            if (pos != line.length()) {
                cout << "Ошибка: Введите целое число (без букв или дробей)." << endl;
                continue;
            }
            if (value >= min && value <= max) return value;
            cout << "Ошибка: Введите число от " << min << " до " << max << "." << endl;
        }
        catch (const invalid_argument&) {
            cout << "Ошибка: Ввод не является числом." << endl;
        }
        catch (const out_of_range&) {
            cout << "Ошибка: Число слишком большое или слишком маленькое." << endl;
        }
    }
}

// Вспомогательный форматтер цены (вынесен из TicketOffice::formatPrice для локального использования)
string formatPrice(double p) {
    std::ostringstream oss;
    double intpart;
    if (std::modf(p, &intpart) == 0.0) {
        oss << static_cast<long long>(intpart);
    }
    else {
        oss << fixed << setprecision(2) << p;
    }
    return oss.str();
}

// ---------- Функции-обработчики меню ----------

void showTariffs(TicketOffice* office) {
    cout << "\n--- Доступные тарифы ---" << endl;
    const vector<Tariff>& tariffs = office->getTariffs();
    if (tariffs.empty()) {
        cout << "Тарифы еще не добавлены." << endl;
        return;
    }
    for (size_t i = 0; i < tariffs.size(); ++i) {
        cout << i + 1 << ". Направление: " << tariffs[i].getDestination()
            << " (Класс: " << tariffs[i].getClassString() << ")"
            << " - Цена: " << formatPrice(tariffs[i].getPrice()) << endl;
    }
}

void handleAddTariff(TicketOffice* office) {
    cout << "\n--- Добавление нового тарифа ---" << endl;
    // направление: только буквы и пробелы
    string dest;
    while (true) {
        dest = getStringInput("Введите направление (только буквы и пробелы): ");
        if (isLettersAndSpaces(dest)) break;
        cout << "Ошибка: направление может содержать только буквы и пробелы. Попробуйте снова." << endl;
    }

    // цена: >=1 и <= 2_000_000 (минимум теперь 1)
    double price = getDoubleInput("Введите цену (max: 2000000): ", 1.0, 2000000.0);

    int classChoice = getIntInput("Выберите класс (1-Эконом, 2-Бизнес, 3-Первый): ", 1, 3);

    Tariff newTariff(dest, price, static_cast<FlightClass>(classChoice));
    office->addTariff(newTariff);

    cout << "Тариф успешно добавлен!" << endl;
}

void handleRemoveTariff(TicketOffice* office) {
    cout << "\n--- Удаление тарифа ---" << endl;
    const vector<Tariff>& tariffs = office->getTariffs();
    if (tariffs.empty()) {
        cout << "Нет тарифов для удаления." << endl;
        return;
    }
    showTariffs(office);
    int tariffCount = tariffs.size();
    int tariffChoice = getIntInput("Выберите номер тарифа для удаления: ", 1, tariffCount);
    if (office->removeTariff(tariffChoice - 1)) cout << "Тариф успешно удален!" << endl;
    else cout << "Ошибка при удалении тарифа." << endl;
}

void handleSellTicket(TicketOffice* office) {
    cout << "\n--- Продажа билета ---" << endl;
    if (office->getTariffs().empty()) {
        cout << "Ошибка: Нельзя продать билет, нет доступных тарифов." << endl;
        return;
    }
    showTariffs(office);
    int tariffCount = office->getTariffs().size();
    int tariffChoice = getIntInput("Выберите номер тарифа: ", 1, tariffCount);

    cout << "\nВведите данные пассажира:" << endl;
    string name = getNameInput("ФИО: ");
    string series = getPassportSeries();
    string number = getPassportNumber();
    string passportCombined = series + " " + number;

    Passenger newPassenger(name, passportCombined);
    if (office->sellTicket(newPassenger, tariffChoice - 1)) {
        cout << "Билет успешно продан!" << endl;
    }
    else {
        cout << "Ошибка при продаже билета (неверный тариф)." << endl;
    }
}

void handlePassengerTotal(TicketOffice* office) {
    cout << "\n--- Расчет стоимости для пассажира ---" << endl;
    cout << "Введите паспорт для поиска (формат: серия и номер):" << endl;
    string series = getPassportSeries();
    string number = getPassportNumber();
    string passportCombined = series + " " + number;

    double total = office->calculateTotalForPassenger(passportCombined);
    if (total > 0.0) {
        cout << "Общая стоимость билета для паспорта " << passportCombined << ": " << formatPrice(total) << endl;
    }
    else {
        cout << "Пассажир с такими паспортными данными не найден или не покупал билеты." << endl;
    }
}

void handleTotalRevenue(TicketOffice* office) {
    cout << "\n--- Общая выручка кассы ---" << endl;
    double total = office->calculateTotalRevenue();
    cout << "Общая стоимость всех проданных билетов: " << formatPrice(total) << endl;
}

void showMenu() {
    cout << "\n========= Меню Кассы Аэропорта =========\n";
    cout << "1. Показать доступные тарифы\n";
    cout << "2. Добавить новый тариф\n";
    cout << "3. Удалить тариф\n";
    cout << "4. Зарегистрировать продажу билета\n";
    cout << "5. Показать билеты пассажира (по паспорту)\n";
    cout << "6. Показать общую выручку кассы\n";
    cout << "7. Показать все проданные билеты\n";
    cout << "0. Выход\n";
    cout << "=======================================\n";
}

// ---------- main ----------
int main() {
    setlocale(LC_ALL, "");
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    TicketOffice* office = TicketOffice::getInstance();

    // Примеры тарифов
    office->addTariff(Tariff("Москва", 15000.0, ECONOMY));
    office->addTariff(Tariff("Токио", 75000.0, BUSINESS));
    office->addTariff(Tariff("Париж", 45000.0, FIRST));

    int choice;
    do {
        showMenu();
        choice = getIntInput("Ваш выбор: ", 0, 7);
        switch (choice) {
        case 1:
            showTariffs(office);
            break;
        case 2:
            handleAddTariff(office);
            break;
        case 3:
            handleRemoveTariff(office);
            break;
        case 4:
            handleSellTicket(office);
            break;
        case 5:
            handlePassengerTotal(office);
            break;
        case 6:
            handleTotalRevenue(office);
            break;
        case 7:
            office->showSoldTickets();
            break;
        case 0:
            cout << "Завершение работы." << endl;
            break;
        default:
            break;
        }
    } while (choice != 0);

    TicketOffice::cleanup();
    return 0;
}
