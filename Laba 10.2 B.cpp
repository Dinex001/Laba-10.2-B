#define NOMINMAX                    

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cmath>
#include <Windows.h>                
using namespace std;

// перелік спеціальностей
enum Speciality { KOMP_NAUKY, INFORMATYKA, MAT_EKONOMIKA, FIZ_INFORMATYKA, TRUD_NAVCHANNYA };

const int SPECIALITY_COUNT = 5;     // кількість спеціальностей у переліку

// назви спеціальностей для виведення (індекс = значення переліку)
const string specialityStr[] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

// інформація про студента
struct Student
{
    string      surname;            // прізвище
    int         course;             // курс
    Speciality  speciality;         // спеціальність
    int         physics;            // оцінка з фізики
    int         math;               // оцінка з математики
    union                           // третя оцінка залежить від спеціальності:
    {
        int programming;            // "Комп'ютерні науки" - програмування
        int numMethods;             // "Інформатика" - чисельні методи
        int pedagogy;               // решта спеціальностей - педагогіка
    };
};

// --- введення даних -------------------------------------------------------
int        ReadInt(const string& prompt, const int minValue, const int maxValue);
double     ReadDouble(const string& prompt, const double minValue, const double maxValue);
string     ReadString(const string& prompt);
Speciality ReadSpeciality(const string& prompt);

// --- меню, формування та вивід --------------------------------------------
void PrintMenu();
void Create(Student* p, const int N);
void PrintHeader();
void PrintRow(const int number, const Student& s);
void PrintFooter();
void Print(const Student* p, const int N);
void PrintIndexSorted(const Student* p, const int* I, const int N);

// --- порівняння, впорядкування та пошук -----------------------------------
int  ThirdGrade(const Student& s);
int  AverageKey(const Student& s);
int  CompareKeys(const int averageKeyA, const Speciality specialityA, const string& surnameA,
    const int averageKeyB, const Speciality specialityB, const string& surnameB);
int  CompareStudents(const Student& a, const Student& b);
bool IsSorted(const Student* p, const int N);
void Sort(Student* p, const int N);
int  BinSearch(const Student* p, const int N,
    const string& surname, const Speciality speciality, const double average);
int* IndexSort(const Student* p, const int N);

// ---------------------------------------------------------------------------
int main()
{                                   // забезпечення відображення кирилиці:
    SetConsoleCP(1251);             // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);       // встановлення сторінки win-cp1251 в потік виводу

    int N = ReadInt("Введіть кількість студентів: ", 1, 1000);

    Student* p = new Student[N];    // динамічний масив структур
    bool filled = false;            // чи введено дані в масив

    int menuItem;
    do
    {
        PrintMenu();
        menuItem = ReadInt("Введіть значення: ", 0, 5);
        cout << endl;

        if (menuItem >= 2 && !filled)       // усі пункти, крім введення, потребують даних
        {
            cout << "Спочатку введіть дані (пункт 1)!" << endl;
            continue;
        }

        switch (menuItem)
        {
        case 1:
            Create(p, N);
            filled = true;
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            Sort(p, N);
            cout << "Масив фізично впорядковано." << endl;
            Print(p, N);
            break;
        case 4:
            if (!IsSorted(p, N))            // бінарний пошук працює лише в впорядкованому масиві
            {
                cout << "Масив не впорядковано! Спочатку виконайте пункт 3." << endl;
            }
            else
            {
                cout << "Введіть ключі пошуку:" << endl;
                string surname = ReadString("     прізвище: ");
                Speciality speciality = ReadSpeciality("     спеціальність: ");
                double average = ReadDouble("     середній бал (2-5, через крапку): ", 2.0, 5.0);
                cout << endl;

                int found = BinSearch(p, N, surname, speciality, average);
                if (found != -1)
                    cout << "Знайдено студента в позиції " << found + 1 << endl;
                else
                    cout << "Шуканого студента не знайдено" << endl;
            }
            break;
        case 5:
        {
            int* I = IndexSort(p, N);       // індексний масив
            PrintIndexSorted(p, I, N);
            delete[] I;                     // знищуємо індексний масив
            break;
        }
        case 0:
            break;
        }
    } while (menuItem != 0);

    delete[] p;                     // знищуємо динамічний масив
    return 0;
}

// ---------------------------------------------------------------------------
// вводить ціле число, поки воно не потрапить у діапазон [minValue; maxValue]
int ReadInt(const string& prompt, const int minValue, const int maxValue)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue)
        {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');   // видаляємо решту рядка
            return value;
        }

        cout << "Помилка введення! Введіть ціле число від "
            << minValue << " до " << maxValue << "." << endl;
        cin.clear();                                        // скидаємо стан помилки потоку
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');// видаляємо некоректні символи
    }
}

// вводить дійсне число, поки воно не потрапить у діапазон [minValue; maxValue]
double ReadDouble(const string& prompt, const double minValue, const double maxValue)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue)
        {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return value;
        }

        cout << "Помилка введення! Введіть число від "
            << minValue << " до " << maxValue << "." << endl;
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    }
}

// вводить непорожній рядок
string ReadString(const string& prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        getline(cin, s);
        if (!s.empty())
            return s;
        cout << "Помилка введення! Рядок не може бути порожнім." << endl;
    }
}

// виводить перелік спеціальностей і вводить вибрану
Speciality ReadSpeciality(const string& prompt)
{
    cout << "     спеціальності:" << endl;
    for (int k = 0; k < SPECIALITY_COUNT; k++)
        cout << "          " << k << " - " << specialityStr[k] << endl;
    return (Speciality)ReadInt(prompt, 0, SPECIALITY_COUNT - 1);
}

// ---------------------------------------------------------------------------
void PrintMenu()
{
    cout << endl << endl;
    cout << "Виберіть дію:" << endl << endl;
    cout << " [1] - введення даних з клавіатури" << endl;
    cout << " [2] - вивід даних на екран" << endl;
    cout << " [3] - фізичне впорядкування даних" << endl;
    cout << " [4] - бінарний пошук студента за прізвищем," << endl;
    cout << "        спеціальністю та середнім балом" << endl;
    cout << " [5] - індексне впорядкування та вивід даних" << endl << endl;
    cout << " [0] - вихід та завершення роботи програми" << endl << endl;
}

void Create(Student* p, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        p[i].surname = ReadString("     прізвище: ");
        p[i].course = ReadInt("     курс (1-6): ", 1, 6);
        p[i].speciality = ReadSpeciality("     спеціальність: ");
        p[i].physics = ReadInt("     оцінка з фізики (2-5): ", 2, 5);
        p[i].math = ReadInt("     оцінка з математики (2-5): ", 2, 5);

        // третя оцінка - залежно від спеціальності
        switch (p[i].speciality)
        {
        case KOMP_NAUKY:
            p[i].programming = ReadInt("     оцінка з програмування (2-5): ", 2, 5);
            break;
        case INFORMATYKA:
            p[i].numMethods = ReadInt("     оцінка з чисельних методів (2-5): ", 2, 5);
            break;
        default:                                            // решта спеціальностей
            p[i].pedagogy = ReadInt("     оцінка з педагогіки (2-5): ", 2, 5);
            break;
        }
        cout << endl;
    }
}

const int LINE = 134;               // довжина горизонтальної лінії таблиці

void PrintHeader()
{
    cout << endl << "Список студентів" << endl;
    cout << string(LINE, '=') << endl;
    cout << "| " << setw(3) << left << "№"
        << " | " << setw(18) << left << "Прізвище"
        << " | " << setw(5) << left << "Курс"
        << " | " << setw(23) << left << "Спеціальність"
        << " | " << setw(8) << left << "Фізика"
        << " | " << setw(11) << left << "Математика"
        << " | " << setw(13) << left << "Програмування"
        << " | " << setw(15) << left << "Чисельні методи"
        << " | " << setw(10) << left << "Педагогіка"
        << " |" << endl;
    cout << string(LINE, '-') << endl;
}

void PrintRow(const int number, const Student& s)
{
    cout << "| " << setw(3) << right << number
        << " | " << setw(18) << left << s.surname
        << " | " << setw(5) << right << s.course
        << " | " << setw(23) << left << specialityStr[s.speciality]
        << " | " << setw(8) << right << s.physics
        << " | " << setw(11) << right << s.math;

    // заповнена лише та клітинка, яка відповідає спеціальності студента
    switch (s.speciality)
    {
    case KOMP_NAUKY:
        cout << " | " << setw(13) << right << s.programming
            << " | " << setw(15) << ""
            << " | " << setw(10) << "";
        break;
    case INFORMATYKA:
        cout << " | " << setw(13) << ""
            << " | " << setw(15) << right << s.numMethods
            << " | " << setw(10) << "";
        break;
    default:
        cout << " | " << setw(13) << ""
            << " | " << setw(15) << ""
            << " | " << setw(10) << right << s.pedagogy;
        break;
    }
    cout << " |" << endl;
}

void PrintFooter()
{
    cout << string(LINE, '=') << endl << endl;
}

// виводить масив у фізичному порядку
void Print(const Student* p, const int N)
{
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(i + 1, p[i]);
    PrintFooter();
}

// виводить масив в порядку, який визначає індексний масив I
void PrintIndexSorted(const Student* p, const int* I, const int N)
{
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(i + 1, p[I[i]]);
    PrintFooter();
}

// ---------------------------------------------------------------------------
// третя оцінка студента - з того поля об'єднання, яке відповідає його спеціальності
int ThirdGrade(const Student& s)
{
    switch (s.speciality)
    {
    case KOMP_NAUKY:
        return s.programming;
    case INFORMATYKA:
        return s.numMethods;
    default:
        return s.pedagogy;
    }
}

// середній бал студента в сотих частках (4.33 -> 433);
// різні середні бали студентів відрізняються щонайменше на 33 сотих, тому
// порівняння за цим ключем відповідає порівнянню за точним середнім балом
int AverageKey(const Student& s)
{
    return (int)lround((s.physics + s.math + ThirdGrade(s)) / 3.0 * 100);
}

// порівнює два набори ключів: середній бал (у сотих), назва спеціальності, прізвище;
// повертає від'ємне число, 0 або додатне число (A менше, дорівнює, більше за B)
int CompareKeys(const int averageKeyA, const Speciality specialityA, const string& surnameA,
    const int averageKeyB, const Speciality specialityB, const string& surnameB)
{
    if (averageKeyA != averageKeyB)
        return averageKeyA < averageKeyB ? -1 : 1;

    int byName = specialityStr[specialityA].compare(specialityStr[specialityB]);
    if (byName != 0)
        return byName;

    return surnameA.compare(surnameB);
}

// порівнює двох студентів за ключами впорядкування
int CompareStudents(const Student& a, const Student& b)
{
    return CompareKeys(AverageKey(a), a.speciality, a.surname,
        AverageKey(b), b.speciality, b.surname);
}

// перевіряє, чи впорядковано масив
bool IsSorted(const Student* p, const int N)
{
    for (int i = 0; i < N - 1; i++)
        if (CompareStudents(p[i], p[i + 1]) > 0)
            return false;
    return true;
}

// фізичне впорядкування масиву методом "бульбашки"
void Sort(Student* p, const int N)
{
    Student tmp;
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
            if (CompareStudents(p[i1], p[i1 + 1]) > 0)
            {
                tmp = p[i1];
                p[i1] = p[i1 + 1];
                p[i1 + 1] = tmp;
            }
}

// бінарний пошук у фізично впорядкованому масиві;
// повертає індекс знайденого елемента або -1, якщо шуканий елемент відсутній
int BinSearch(const Student* p, const int N,
    const string& surname, const Speciality speciality, const double average)
{
    const int averageKey = (int)lround(average * 100);

    int L = 0, R = N - 1, m;
    while (L <= R)
    {
        m = (L + R) / 2;
        int c = CompareKeys(AverageKey(p[m]), p[m].speciality, p[m].surname,
            averageKey, speciality, surname);
        if (c == 0)
            return m;
        if (c < 0)
            L = m + 1;
        else
            R = m - 1;
    }
    return -1;
}

// індексне впорядкування: будує індексний масив методом вставки;
// сам масив структур не змінюється
int* IndexSort(const Student* p, const int N)
{
    int* I = new int[N];            // створили індексний масив
    for (int i = 0; i < N; i++)
        I[i] = i;                   // заповнили його початковими даними

    int i, j, value;                // починаємо сортувати масив індексів
    for (i = 1; i < N; i++)
    {
        value = I[i];
        for (j = i - 1; j >= 0 && CompareStudents(p[I[j]], p[value]) > 0; j--)
            I[j + 1] = I[j];
        I[j + 1] = value;
    }
    return I;
}