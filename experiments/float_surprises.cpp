#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdint>

int main() {
    std::cout << std::setprecision(17);

    //Опыт 1 (сравнение 0,1 + 0,2 и 0,3)
    std::cout << "Опыт 1. Сравнение 0.1 + 0.2 и 0.3 \n";
    double a1 = 0.1, b1 = 0.2, c1 = 0.3;

    std::cout << "Сумма 0.1 + 0.2 = " << a1 + b1 << "\n";
    std::cout << "Равны ли результаты? " << (a1 + b1 == c1 ? "Да" : "Нет") << "\n";
    std::cout << "Сумма в hexfloat = " << std::hexfloat << a1 + b1 << std::defaultfloat << "\n";

    //Опыт 2 (поглощение малого числа)
    std::cout << "Опыт 2. Поглощение малого числа \n";
    double a2 = 1e16, b2 = 1.0;
    std::cout << "(a + b) - a == " << (a2 + b2) - a2 << "\n";

    //Опыт 3 (предел точности 2^53)
    std::cout << "Опыт 3. Предел точности 2^53 \n";
    double p53 = std::ldexp(1.0, 53);
    double p53p1 = p53 + 1.0;

    std::cout << "2^53 = " << p53 << "\n";
    std::cout << "2^53 + 1 = " << p53p1 << "\n";
    std::cout << "Изменилось ли число? " << (p53 == p53p1 ? "Нет" : "Да") << "\n";
    
    return 0;
}