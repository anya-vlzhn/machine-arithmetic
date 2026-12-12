#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>

int main() {
    std::cout << std::setprecision(17);

    //Опыт 1 (поглощение малого числа)
    std::cout << "Опыт 1. Поглощение малого числа \n";
    double big = 1e16;
    double small = 1.0;
    std::cout << "big = 10^16, small = 1.0\n";
    std::cout << "big + small = " << (big + small) << "\n";
    std::cout << "Ожидалось: 10000000000000001\n\n";

    //Опыт 2 (неассоциативность сложения)
    std::cout << "Опыт 2. Неассоциативность сложения \n";
    double a = 1e16;
    double b = -1e16;
    double c = 1.0;
    
    double res1 = (a + b) + c;
    double res2 = a + (b + c);
    
    std::cout << "a = 10^16, b = -10^16, c = 1.0\n";
    std::cout << "(a + b) + c = " << res1 << "\n";
    std::cout << "a + (b + c) = " << res2 << "\n";
    std::cout << "Равны ли результаты? " << (res1 == res2 ? "Да" : "Нет") << "\n\n";

    //Опыт 3 (предел целых чисел в double 2^53)
    std::cout << "Опыт 3. Предел целых чисел в double (2^53) \n";
    double p53 = std::ldexp(1.0, 53);
    double p53p1 = p53 + 1.0;
    std::cout << "2^53 = " << p53 << "\n";
    std::cout << "2^53 + 1 = " << p53p1 << "\n";
    std::cout << "Изменилось ли число? " << (p53 == p53p1 ? "Нет" : "Да") << "\n\n";

    //Исправление опыта 1
    std::cout << "Исправление 1. Отдельное накопление \n";
    double bad_sum = 1e16;
    double small_sum = 0.0;
    for (int i = 0; i < 100; ++i) {
        bad_sum += 1.0; 
        small_sum += 1.0;
    }
    double fixed_sum = 1e16 + small_sum;
    std::cout << "Плохая сумма (100 раз +1): " << bad_sum << "\n";
    std::cout << "Исправленная сумма: " << fixed_sum << "\n\n";

    //Исправление опыта 2
    std::cout << "Исправление 2. Перестановка операций \n";
    std::vector<double> data = {1e16, 1e16, 1.0, 1.0, 1.0}; 
    double bad_order_sum = 0;
    for (double x : data) bad_order_sum += x;

    std::sort(data.begin(), data.end(), [](double a, double b) {
    return std::abs(a) < std::abs(b);
    });
    double good_order_sum = 0;
    for (double x : data) good_order_sum += x;

    std::cout << "Сумма в исходном порядке: " << bad_order_sum << "\n";
    std::cout << "Сумма с сортировкой: " << good_order_sum << "\n\n";

    //Исправление опыта 3
    std::cout << "Исправление 3. Целочисленный тип \n";
    long long int_big = 10000000000000000LL;
    long long int_fixed = int_big + 100;
    std::cout << "Целочисленная сумма: " << int_fixed << "\n";

    return 0;
}