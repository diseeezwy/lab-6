#include <iostream>
#include <string>
#include <limits>

using namespace std;

const int N = 50;        // максимальний розмір масиву
const int SIZE18 = 10;   // фіксований розмір масиву для Array18

// ---------- Допоміжні функції введення ----------

// Введення цілого числа з перевіркою коректності
int input_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();                                         // скидаємо стан помилки
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // чистимо буфер
            cout << "Помилка! Будь ласка, введіть ціле число!" << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Введення ненульового цілого числа
int input_nonzero_int(const string& prompt) {
    while (true) {
        int value = input_int(prompt);
        if (value != 0) return value;
        cout << "Помилка! Елемент має бути ненульовим!" << endl;
    }
}

// Введення розміру масиву з діапазону [min_n, max_n];
// якщо only_even == true, розмір має бути парним
int input_size(const string& prompt, int min_n, int max_n, bool only_even) {
    while (true) {
        int value = input_int(prompt);
        if (value < min_n || value > max_n)
            cout << "Помилка! Розмір має бути в межах " << min_n << ".." << max_n << "!" << endl;
        else if (only_even && value % 2 != 0)
            cout << "Помилка! Розмір має бути парним числом!" << endl;
        else
            return value;
    }
}

// ---------- Введення / виведення масивів ----------

// Введення n елементів масиву; allow_zero == false забороняє нулі
void input_array(int arr[N], const int n, const bool allow_zero) {
    for (int i = 0; i < n; i++) {
        string prompt = "Element " + to_string(i + 1) + ": ";
        arr[i] = allow_zero ? input_int(prompt) : input_nonzero_int(prompt);
    }
}

// Виведення масиву в рядок в порядку зростання індексів
void output_array(const int arr[N], const int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// ---------- Завдання 1 (Array18): аналіз масиву ----------

// Повертає перший елемент AK, що задовольняє AK < A10, або 0, якщо такого немає.
// Останній елемент (A10) не перевіряємо: A10 < A10 неможливо.
int find_first_less_than_last(const int arr[N], const int n) {
    for (int i = 0; i < n - 1; i++)
        if (arr[i] < arr[n - 1])
            return arr[i];   // знайшли перший - виходимо
    return 0;                // таких елементів немає
}

// Array18. Дано масив A ненульових цілих чисел розміру 10.
// Вивести значення першого з елементів AK, що задовольняють AK < A10.
// Якщо таких немає, вивести 0.
void task_array18() {
    int array[N];
    int n = SIZE18;          // розмір фіксований за умовою

    cout << endl << "=== Array18 ===" << endl;
    cout << "Введіть " << n << " ненульових цілих чисел." << endl;
    input_array(array, n, false);

    cout << "Array elements: " << endl;
    output_array(array, n);

    int result = find_first_less_than_last(array, n);
    cout << "Result: " << result << endl;
}

// ---------- Завдання 2 (Array70): перетворення масиву ----------

// Міняє місцями першу і другу половини масиву (n - парне).
// Допоміжний масив не використовується: обмінюємо елемент i з елементом i + n/2.
void swap_halves(int arr[N], const int n) {
    int half = n / 2;
    for (int i = 0; i < half; i++) {
        int tmp = arr[i];
        arr[i] = arr[i + half];
        arr[i + half] = tmp;
    }
}

// Array70. Дано масив розміру N (N - парне число).
// Поміняти місцями першу і другу половини масиву.
void task_array70() {
    int array[N];
    int n;

    cout << endl << "=== Array70 ===" << endl;
    n = input_size("Count of elements (even, 2.." + to_string(N) + "): ", 2, N, true);
    input_array(array, n, true);

    cout << "Original array: " << endl;
    output_array(array, n);

    swap_halves(array, n);

    cout << "Modified array: " << endl;
    output_array(array, n);
}

// ---------- Завдання 3: головне меню ----------

int main() {
    int choice;
    do {
        cout << endl << "----- MENU -----" << endl;
        cout << "1 - Array18 (аналіз масиву)" << endl;
        cout << "2 - Array70 (перетворення масиву)" << endl;
        cout << "0 - Вихід" << endl;
        choice = input_int("Ваш вибір: ");

        switch (choice) {
            case 1: task_array18(); break;
            case 2: task_array70(); break;
            case 0: cout << "Програму завершено." << endl; break;
            default: cout << "Невірний пункт меню!" << endl;
        }
    } while (choice != 0);

    return 0;
}