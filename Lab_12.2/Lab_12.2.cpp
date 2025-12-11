#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>
#include <locale.h>

using namespace std;

enum Specializacia { KN, INF, ME, FINF, TN };
enum Kurs { I = 1, II, III, IV, V, VI };

struct Student
{
    char prizv[100]; 
    Kurs kurs;
    Specializacia specializacia;
    unsigned physics;
    unsigned math;
    union
    {
        int program;
        int chusmet;
        int pedagogika;
    };
};

void Create(const char* fName);
void Print(const char* fName);
void PrintAverage(const char* fName);
int CountHighAverage(const char* fName); // Повертає кількість, а не друкує
void PrintBestSubjectStats(const char* fName); // Друкує статистику 
double GetAverageGrade(Student s); 

int main()
{
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fName[100];
    cout << "Введіть ім'я файлу: ";
    cin >> fName;

    int menuItem;
    do {
        cout << endl;
        cout << "Виберіть дію:" << endl;
        cout << " [1] - Введення даних у файл" << endl;
        cout << " [2] - Вивід даних на екран (Таблиця)" << endl;
        cout << " [3] - Вивід середніх балів" << endl;
        cout << " [4] - Підрахунок відмінників (>4.5)" << endl;
        cout << " [5] - Статистика по предметах" << endl;
        cout << " [0] - Вихід" << endl;
        cout << "Введіть значення: "; cin >> menuItem;
        cout << endl;

        switch (menuItem)
        {
        case 1:
            Create(fName);
            break;
        case 2:
            Print(fName);
            break;
        case 3:
            PrintAverage(fName);
            break;
        case 4:
        {
            int count = CountHighAverage(fName);
            cout << "Загальна кількість відмінників (>4.5): " << count << endl;
        }
        break;
        case 5:
            PrintBestSubjectStats(fName);
            break;
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення! " << endl;
        }
    } while (menuItem != 0);

    return 0;
}

void Create(const char* fName)
{
    ofstream f(fName, ios::binary); 
    if (!f) {
        cerr << "Помилка відкриття файлу для запису!" << endl;
        return;
    }

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;

    Student s; 
    int specializacia;
    int kurs;

    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.ignore(); 
        cout << " прізвище: ";
        cin.getline(s.prizv, 99); 

        cout << " курс: ";
        cin >> kurs;
        s.kurs = (Kurs)kurs;

        cout << " спеціалізація (0 - КН, 1 - Інф, 2 - Мат.Ек, 3 - Фіз.Інф, 4 - Труд.Нав): ";
        cin >> specializacia;
        s.specializacia = (Specializacia)specializacia;

        cout << " оцінка з фізики: "; cin >> s.physics;
        cout << " оцінка з математики: "; cin >> s.math;

        s.program = 0;

        switch (s.specializacia)
        {
        case KN:
            cout << " оцінка з програмування: "; cin >> s.program;
            break;
        case INF:
            cout << " оцінка з чисельних методів: "; cin >> s.chusmet;
            break;
        case ME:
        case FINF:
        case TN:
            cout << " оцінка з педагогіки: "; cin >> s.pedagogika;
            break;
        }

        f.write((char*)&s, sizeof(Student));
        cout << endl;
    }
    f.close();
}

void Print(const char* fName)
{
    ifstream f(fName, ios::binary); 
    if (!f) {
        cerr << "Помилка відкриття файлу для читання" << endl;
        return;
    }

    string strSpecializacia[] = { "КН", "Інформ.", "Мат.Ек.", "Фіз.Інф.", "Труд.Нав." };

    cout << "==========================================================================================" << endl;
    cout << "| № |    Прізвище    | Курс | Спеціальн. | Фіз | Мат | Прог | ЧисМ | Педаг |" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;

    Student s;
    int i = 0;

    while (f.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(1) << right << i + 1 << " ";
        cout << "| " << setw(14) << left << s.prizv;
        cout << "| " << setw(4) << right << s.kurs << " ";
        cout << "| " << setw(10) << left << strSpecializacia[s.specializacia] << " ";
        cout << "| " << setw(3) << right << s.physics << " ";
        cout << "| " << setw(3) << right << s.math << " ";

        switch (s.specializacia)
        {
        case KN:
            cout << "| " << setw(4) << right << s.program << " ";
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(7) << " ";
            break;

        case INF:
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(5) << right << s.chusmet << " ";
            cout << "|" << setw(7) << " ";
            break;

        case ME:
        case FINF:
        case TN:
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(6) << right << s.pedagogika << " ";
            break;
        }

        cout << "|" << endl;
        i++;
    }
    cout << "==========================================================================================" << endl;
    f.close();
}

double GetAverageGrade(Student s)
{
    double thirdSubject = 0;
    switch (s.specializacia)
    {
    case KN:
        thirdSubject = s.program;
        break;
    case INF:
        thirdSubject = s.chusmet;
        break;
    case ME:
    case FINF:
    case TN:
        thirdSubject = s.pedagogika;
        break;
    }
    return (s.physics + s.math + thirdSubject) / 3.0;
}

void PrintAverage(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу" << endl;
        return;
    }

    cout << "=======================================" << endl;
    cout << "|       СЕРЕДНІ БАЛИ СТУДЕНТІВ        |" << endl;
    cout << "---------------------------------------" << endl;

    Student s;
    while (f.read((char*)&s, sizeof(Student)))
    {
        double avg = GetAverageGrade(s);
        cout << "| " << setw(15) << left << s.prizv
            << " | " << fixed << setprecision(2) << avg << "              |" << endl;
    }
    cout << "=======================================" << endl << endl;
    f.close();
}

int CountHighAverage(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу" << endl;
        return 0;
    }

    int count = 0;
    Student s;

    while (f.read((char*)&s, sizeof(Student)))
    {
        if (GetAverageGrade(s) > 4.5)
        {
            count++;
        }
    }

    f.close();
    return count;
}

void PrintBestSubjectStats(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу" << endl;
        return;
    }

    double sumPhys = 0, sumMath = 0, sumProg = 0, sumChusmet = 0, sumPedag = 0;
    int countProg = 0, countChusmet = 0, countPedag = 0;
    int N = 0; 

    Student s;
    while (f.read((char*)&s, sizeof(Student)))
    {
        N++;
        sumPhys += s.physics;
        sumMath += s.math;

        switch (s.specializacia)
        {
        case KN:
            sumProg += s.program;
            countProg++;
            break;
        case INF:
            sumChusmet += s.chusmet;
            countChusmet++;
            break;
        case ME:
        case FINF:
        case TN:
            sumPedag += s.pedagogika;
            countPedag++;
            break;
        }
    }
    f.close();

    if (N == 0) {
        cout << "Файл порожній." << endl;
        return;
    }

    double avgPhys = sumPhys / N;
    double avgMath = sumMath / N;
    double avgProg = (countProg > 0) ? sumProg / countProg : 0;
    double avgChusmet = (countChusmet > 0) ? sumChusmet / countChusmet : 0;
    double avgPedag = (countPedag > 0) ? sumPedag / countPedag : 0;

    cout << "Статистика успішності по предметах:" << endl;
    cout << "-----------------------------------" << endl;
    cout << "Фізика:            " << fixed << setprecision(2) << avgPhys << endl;
    cout << "Математика:        " << avgMath << endl;
    if (countProg > 0) cout << "Програмування:     " << avgProg << endl;
    if (countChusmet > 0) cout << "Чисельні методи:   " << avgChusmet << endl;
    if (countPedag > 0) cout << "Педагогіка:        " << avgPedag << endl;
    cout << "-----------------------------------" << endl;

    double maxAvg = avgPhys;

    if (avgMath > maxAvg) maxAvg = avgMath;
    if (countProg > 0 && avgProg > maxAvg) maxAvg = avgProg;
    if (countChusmet > 0 && avgChusmet > maxAvg) maxAvg = avgChusmet;
    if (countPedag > 0 && avgPedag > maxAvg) maxAvg = avgPedag;

    cout << "ПРЕДМЕТ(И) З НАЙВИЩОЮ УСПІШНІСТЮ (" << maxAvg << "):" << endl;

    if (avgPhys == maxAvg) cout << "- Фізика" << endl;
    if (avgMath == maxAvg) cout << "- Математика" << endl;
    if (countProg > 0 && avgProg == maxAvg) cout << "- Програмування" << endl;
    if (countChusmet > 0 && avgChusmet == maxAvg) cout << "- Чисельні методи" << endl;
    if (countPedag > 0 && avgPedag == maxAvg) cout << "- Педагогіка" << endl;

    cout << endl;
}