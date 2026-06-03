#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ИНТЕРФЕЙСНЫЙ КЛАСС (начало иерархии)
// Абстрактный класс — нельзя создать объект напрямую.
// Задаёт контракт: каждый потомок обязан реализовать Show() и CalcDensity().
class ICountry {
public:
    virtual void Show() const = 0;        // чисто виртуальная функция
    virtual double CalcDensity() const = 0; // чисто виртуальная функция
    virtual ~ICountry() = 0;              // виртуальный деструктор
};

ICountry::~ICountry() {}


//  ШАБЛОННЫЙ КЛАСС
// T — параметр типа, подставляется при создании объекта (например, double)
template <typename T>
class CountryTemplate : public ICountry {
private:
    static int num; // статическое поле — счётчик всех созданных объектов

protected:
    // ИНКАПСУЛЯЦИЯ — поля скрыты в protected, снаружи недоступны напрямую
    string name;
    T area;
    T population;

public:
    CountryTemplate();
    CountryTemplate(const string& name, T area, T population);
    CountryTemplate(const CountryTemplate<T>& other); // конструктор копирования
    virtual ~CountryTemplate() {}

    // ПОЛИМОРФИЗМ — виртуальные методы, переопределяются в потомках
    virtual void Show() const override;
    virtual double CalcDensity() const override;

    // СТАТИЧЕСКИЙ МЕТОД — вызывается через имя класса, без объекта
    static void ShowNum();

    // ИНКАПСУЛЯЦИЯ — геттеры: доступ к полям на чтение
    string GetName() const { return name; }
    T GetArea() const { return area; }
    T GetPopulation() const { return population; }

    // ИНКАПСУЛЯЦИЯ — сеттеры: доступ к полям на запись с проверкой
    void SetName(const string& n) { name = n; }
    void SetArea(T a) { if (a >= 0) area = a; }          // защита от отрицательных значений
    void SetPopulation(T p) { if (p >= 0) population = p; }

    // ПЕРЕГРУЗКА ОПЕРАТОРА << — позволяет писать cout << объект
    friend ostream& operator<<(ostream& os, const CountryTemplate<T>& c) {
        c.Show();
        return os;
    }
};


// НАСЛЕДОВАНИЕ — Республика
// RepublicTemplate наследует CountryTemplate: получает все его поля и методы,
// добавляет своё поле regions
template <typename T>
class RepublicTemplate : public CountryTemplate<T> {
private:
    int regions;
    static int numRepublic; // статический счётчик только для республик

public:
    RepublicTemplate();
    RepublicTemplate(const string& name, T area, T population, int regions);
    RepublicTemplate(const RepublicTemplate<T>& other); // конструктор копирования

    // ПОЛИМОРФИЗМ — переопределяем Show() родителя
    void Show() const override;

    // ИНКАПСУЛЯЦИЯ — геттер для regions
    int GetRegions() const;
    double CalcAreaPerRegion() const;

    // СТАТИЧЕСКИЙ МЕТОД — счётчик республик
    static void ShowNum();

    // ПЕРЕГРУЗКА ОПЕРАТОРА <<
    friend ostream& operator<<(ostream& os, const RepublicTemplate<T>& c) {
        c.Show();
        return os;
    }
};


// НАСЛЕДОВАНИЕ — Монархия
// MonarchyTemplate наследует CountryTemplate: получает все его поля и методы,
// добавляет своё поле monarch
template <typename T>
class MonarchyTemplate : public CountryTemplate<T> {
private:
    string monarch;
    static int numMonarchy; // статический счётчик только для монархий

public:
    MonarchyTemplate();
    MonarchyTemplate(const string& name, T area, T population, const string& monarch);
    MonarchyTemplate(const MonarchyTemplate<T>& other); // конструктор копирования

    // ПОЛИМОРФИЗМ — переопределяем Show() родителя
    void Show() const override;

    // ИНКАПСУЛЯЦИЯ — геттер для monarch
    string GetMonarch() const;

    // СТАТИЧЕСКИЙ МЕТОД — счётчик монархий
    static void ShowNum();

    // ПЕРЕГРУЗКА ОПЕРАТОРА <<
    friend ostream& operator<<(ostream& os, const MonarchyTemplate<T>& c) {
        c.Show();
        return os;
    }
};


// Инициализация статических полей вне класса — обязательно
template <typename T> int CountryTemplate<T>::num = 0;
template <typename T> int RepublicTemplate<T>::numRepublic = 0;
template <typename T> int MonarchyTemplate<T>::numMonarchy = 0;


// Реализация CountryTemplate

template <typename T>
CountryTemplate<T>::CountryTemplate()
        : name("Unknown"), area(0), population(0) { num++; }

template <typename T>
CountryTemplate<T>::CountryTemplate(const string& name, T area, T population)
        : name(name), area(area), population(population) { num++; }

// КОНСТРУКТОР КОПИРОВАНИЯ — копирует поля из другого объекта, увеличивает счётчик
template <typename T>
CountryTemplate<T>::CountryTemplate(const CountryTemplate<T>& other)
        : name(other.name), area(other.area), population(other.population) { num++; }



// ПОЛИМОРФНЫЙ МЕТОД — базовая реализация Show()
template <typename T>
void CountryTemplate<T>::Show() const {
    cout << "Страна: " << name << endl;
    cout << "\tПлощадь: " << area << " тыс. км^2" << endl;
    cout << "\tНаселение: " << population << " млн чел." << endl;
}

// ПОЛИМОРФНЫЙ МЕТОД — вычисление плотности населения
template <typename T>
double CountryTemplate<T>::CalcDensity() const {
    if (area == 0) return 0;
    return (population * 1000000.0) / (area * 1000.0);
}

// СТАТИЧЕСКИЙ МЕТОД — выводит общий счётчик
template <typename T>
void CountryTemplate<T>::ShowNum() {
    cout << "Всего создано стран: " << num << endl;
}


// Реализация RepublicTemplate

template <typename T>
RepublicTemplate<T>::RepublicTemplate()
        : CountryTemplate<T>(), regions(0) { numRepublic++; }

template <typename T>
RepublicTemplate<T>::RepublicTemplate(const string& name, T area, T population, int regions)
        : CountryTemplate<T>(name, area, population), regions(regions) { numRepublic++; }

// КОНСТРУКТОР КОПИРОВАНИЯ — вызывает копирование родителя, копирует regions
template <typename T>
RepublicTemplate<T>::RepublicTemplate(const RepublicTemplate<T>& other)
        : CountryTemplate<T>(other), regions(other.regions) { numRepublic++; }

// ПОЛИМОРФИЗМ — переопределение Show(): вызывает родителя и добавляет своё
template <typename T>
void RepublicTemplate<T>::Show() const {
    CountryTemplate<T>::Show(); // РАННЕЕ СВЯЗЫВАНИЕ — явный вызов метода родителя
    cout << "\tТип: Республика" << endl;
    cout << "\tКоличество регионов: " << regions << endl;
}

template <typename T>
int RepublicTemplate<T>::GetRegions() const { return regions; }

template <typename T>
double RepublicTemplate<T>::CalcAreaPerRegion() const {
    if (regions == 0) return 0;
    return static_cast<double>(this->area) / regions;
}

// СТАТИЧЕСКИЙ МЕТОД — счётчик республик
template <typename T>
void RepublicTemplate<T>::ShowNum() {
    cout << "Всего создано республик: " << numRepublic << endl;
}


// Реализация MonarchyTemplate

template <typename T>
MonarchyTemplate<T>::MonarchyTemplate()
        : CountryTemplate<T>(), monarch("Unknown") { numMonarchy++; }

template <typename T>
MonarchyTemplate<T>::MonarchyTemplate(const string& name, T area, T population, const string& monarch)
        : CountryTemplate<T>(name, area, population), monarch(monarch) { numMonarchy++; }

// КОНСТРУКТОР КОПИРОВАНИЯ — вызывает копирование родителя, копирует monarch
template <typename T>
MonarchyTemplate<T>::MonarchyTemplate(const MonarchyTemplate<T>& other)
        : CountryTemplate<T>(other), monarch(other.monarch) { numMonarchy++; }

// ПОЛИМОРФИЗМ — переопределение Show(): вызывает родителя и добавляет своё
template <typename T>
void MonarchyTemplate<T>::Show() const {
    CountryTemplate<T>::Show(); // РАННЕЕ СВЯЗЫВАНИЕ — явный вызов метода родителя, разрешается на этапе компиляции
    cout << "\tТип: Монархия" << endl;
    cout << "\tМонарх: " << monarch << endl;
}

template <typename T>
string MonarchyTemplate<T>::GetMonarch() const { return monarch; }

// СТАТИЧЕСКИЙ МЕТОД — счётчик монархий
template <typename T>
void MonarchyTemplate<T>::ShowNum() {
    cout << "Всего создано монархий: " << numMonarchy << endl;
}


// Вспомогательные функции ввода

string InputString(const string& prompt) {
    string value;
    cout << prompt;
    cin >> value;
    return value;
}

double InputPositiveDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) return value;
        cout << "Введено не число!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int InputPositiveInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) return value;
        cout << "Введено не число!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int InputMenuChoice(int min, int max) {
    int value;
    while (true) {
        cout << "Выбор: ";
        if (cin >> value && value >= min && value <= max) return value;
        cout << "Введите число от " << min << " до " << max << "." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}


int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int choice;
    do {
        cout << "\nВыберите тип страны:" << endl;
        cout << "\t1. Республика" << endl;
        cout << "\t2. Монархия" << endl;
        cout << "\t3. Показать количество созданных объектов" << endl;
        cout << "\t0. Выход" << endl;
        choice = InputMenuChoice(0, 3);

        switch (choice) {
            case 1: {
                string name = InputString("Введите название страны: ");
                double area = InputPositiveDouble("Введите площадь (тыс. км^2): ");
                double population = InputPositiveDouble("Введите население (млн чел.): ");
                int regions = InputPositiveInt("Введите количество регионов: ");

                // ПОЗДНЕЕ СВЯЗЫВАНИЕ — указатель на базовый класс, реальный объект RepublicTemplate
                // Show() определится во время выполнения по реальному типу объекта
                CountryTemplate<double>* country = new RepublicTemplate<double>(name, area, population, regions);

                cout << *country << endl;
                cout << "Плотность населения: " << country->CalcDensity() << " чел/км^2" << endl;

                // ПОЗДНЕЕ СВЯЗЫВАНИЕ через dynamic_cast — приводим к потомку,
                // чтобы вызвать методы которых нет в родителе (CalcAreaPerRegion, GetRegions)
                auto* rep = dynamic_cast<RepublicTemplate<double>*>(country);
                if (rep) {
                    cout << "Площадь на регион: " << rep->CalcAreaPerRegion() << " тыс. км^2" << endl;
                    cout << "Регионов: " << rep->GetRegions() << endl;

                    // КОНСТРУКТОР КОПИРОВАНИЯ — создаём копию объекта
                    RepublicTemplate<double> copy(*rep);
                    cout << "\nКопия республики" << endl;
                    cout << copy << endl;
                }

                delete country;
                break;
            }
            case 2: {
                string name = InputString("Введите название страны: ");
                double area = InputPositiveDouble("Введите площадь (тыс. км^2): ");
                double population = InputPositiveDouble("Введите население (млн чел.): ");
                string monarch = InputString("Введите имя монарха: ");

                // ПОЗДНЕЕ СВЯЗЫВАНИЕ — указатель на базовый класс, реальный объект MonarchyTemplate
                CountryTemplate<double>* country = new MonarchyTemplate<double>(name, area, population, monarch);

                cout << *country << endl;
                cout << "Плотность населения: " << country->CalcDensity() << " чел/км^2" << endl;

                // ПОЗДНЕЕ СВЯЗЫВАНИЕ через dynamic_cast — приводим к потомку,
                // чтобы вызвать GetMonarch(), которого нет в родителе
                auto* mon = dynamic_cast<MonarchyTemplate<double>*>(country);
                if (mon) {
                    cout << "Монарх: " << mon->GetMonarch() << endl;

                    // КОНСТРУКТОР КОПИРОВАНИЯ — создаём копию объекта
                    MonarchyTemplate<double> copy(*mon);
                    cout << "\nКопия монархии" << endl;
                    cout << copy << endl;
                }

                delete country;
                break;
            }
            case 3:
                // СТАТИЧЕСКИЕ МЕТОДЫ — вызов через имя класса без создания объекта
                CountryTemplate<double>::ShowNum();
                RepublicTemplate<double>::ShowNum();
                MonarchyTemplate<double>::ShowNum();
                break;
        }

    } while (choice != 0);

    return 0;
}
