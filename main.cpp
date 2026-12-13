#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int N = 50;                                        // максимальний розмір масиву

// ---------- Оголошення функцій (до main) ----------
int input_int(const string &prompt);                     // введення цілого числа з перевіркою
int input_size(const string &prompt);                    // введення розміру масиву (2..N)
int input_nonzero(const string &prompt);                 // введення ненульового цілого
void input_array_nonzero(int arr[N], int &n);            // введення масиву ненульових цілих
void input_array_real(double arr[N], int &n);            // введення масиву дійсних чисел
void output_array(const int arr[N], const int n);        // виведення цілочисельного масиву
void output_array(const double arr[N], const int n);     // виведення дійсного масиву
int check_alternate(const int arr[N], const int n);      // перевірка чергування знаків
void shift_right_cycle(double arr[N], const int n);      // циклічний зсув вправо на 1
void task_array27();                                     // завдання 1: Array27
void task_array83();                                     // завдання 2: Array83

int main() {
    int menu;
    do {                                                 // багаторазовий вибір завдання
        cout << endl << "Task number (1 - Array27, 2 - Array83, -1 - exit): ";
        cin >> menu;
        if (cin.fail()) {                                // введено не число
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            menu = 0;
        }
        switch (menu) {
            case 1: task_array27(); break;
            case 2: task_array83(); break;
            case -1: cout << "Exit ..." << endl; break;
            default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);
    return 0;
}

// ---------- Визначення функцій (після main) ----------

// Введення коректного цілого числа (повторює запит при помилці)
int input_int(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Enter an integer!" << endl;
        } else {
            return value;
        }
    }
}

// Введення розміру масиву в межах 2..N
int input_size(const string &prompt) {
    int value;
    while (true) {
        value = input_int(prompt);
        if (value < 2 || value > N)
            cout << "Error! Size must be from 2 to " << N << "!" << endl;
        else
            return value;
    }
}

// Введення ненульового цілого числа
int input_nonzero(const string &prompt) {
    int value;
    while (true) {
        value = input_int(prompt);
        if (value == 0)
            cout << "Error! Element must be non-zero!" << endl;
        else
            return value;
    }
}

// Введення масиву ненульових цілих чисел розміром n
void input_array_nonzero(int arr[N], int &n) {
    n = input_size("Count of elements (2..50): ");
    for (int i = 0; i < n; i++)
        arr[i] = input_nonzero("Element " + to_string(i + 1) + ": ");
}

// Введення масиву дійсних чисел розміром n
void input_array_real(double arr[N], int &n) {
    n = input_size("Count of elements (2..50): ");
    for (int i = 0; i < n; i++) {
        while (true) {                                   // повторюємо, поки введено не число
            cout << "Element " << i + 1 << ": ";
            cin >> arr[i];
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error! Enter a number!" << endl;
            } else break;
        }
    }
}

// Виведення цілочисельного масиву в рядок
void output_array(const int arr[N], const int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Виведення дійсного масиву в рядок
void output_array(const double arr[N], const int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Array27: повертає 0, якщо додатні і від'ємні числа чергуються,
// інакше - порядковий номер першого елемента, що порушує закономірність
int check_alternate(const int arr[N], const int n) {
    for (int i = 1; i < n; i++)                          // порівнюємо кожен елемент з попереднім
        if ((arr[i] > 0) == (arr[i - 1] > 0))            // однакові знаки - чергування порушено
            return i + 1;                                // номер елемента (нумерація з 1)
    return 0;                                            // порушень немає
}

// Array83: циклічний зсув елементів вправо на одну позицію (без допоміжних масивів)
void shift_right_cycle(double arr[N], const int n) {
    double last = arr[n - 1];                            // запам'ятовуємо останній елемент
    for (int i = n - 1; i > 0; i--)                      // зсуваємо елементи вправо
        arr[i] = arr[i - 1];
    arr[0] = last;                                       // останній стає першим
}

// Array27: Дан масив ненульових цілих чисел розміру N. Перевірити, чергуються в ньому
// додатні і негативні числа. Якщо чергуються - вивести 0, інакше - номер першого
// елемента, що порушує закономірність.
void task_array27() {
    int arr[N];                                          // масив
    int n;                                               // кількість елементів
    cout << "************* Array27 *****************" << endl;
    input_array_nonzero(arr, n);                         // введення
    cout << "Array elements:" << endl;
    output_array(arr, n);                                // виведення вихідного масиву
    cout << "Result: " << check_alternate(arr, n) << endl; // підрахунок і виведення результату
}

// Array83: Дан масив розміру N. Здійснити циклічний зсув елементів масиву вправо
// на одну позицію (A1 перейде в A2, A2 - в A3, ..., AN - в A1).
void task_array83() {
    double arr[N];                                       // масив
    int n;                                               // кількість елементів
    cout << "************* Array83 *****************" << endl;
    input_array_real(arr, n);                            // введення
    cout << "Original array:" << endl;
    output_array(arr, n);                                // виведення вихідного масиву
    shift_right_cycle(arr, n);                           // перетворення
    cout << "Shifted array:" << endl;
    output_array(arr, n);                                // виведення зміненого масиву
}
