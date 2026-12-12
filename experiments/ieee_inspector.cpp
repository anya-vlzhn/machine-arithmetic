#include <iostream>
#include <iomanip>
#include <cstdint>
#include <bit>
#include <cmath>
#include <string>
#include <cstring>

template <typename T>
std::string to_binary(T value, int bits) {
    std::string res;
    for (int i = bits - 1; i >= 0; --i) {
        res += ((value >> i) & 1) ? '1' : '0';
        if (i % 4 == 0 && i != 0) res += ' ';
    }
    return res;
}

void inspect_double(double val) {
    uint64_t bits;
    std::memcpy(&bits, &val, sizeof(val));
    uint64_t sign_bit = (bits >> 63) & 1;
    uint64_t exponent_bits = (bits >> 52) & 0x7FF;
    uint64_t fraction_bits = bits & 0xFFFFFFFFFFFFF;

    int exponent_val = static_cast<int>(exponent_bits) - 1023;

    std::cout << "Инспектор числа: " << val << "\n";
    std::cout << "Hexfloat: " << std::hexfloat << val << std::defaultfloat << "\n";
    std::cout << "Биты (64): " << to_binary(bits, 64) << "\n\n";

    std::cout << "Знак (s): " << sign_bit << " (" << (sign_bit ? "отрицательное" : "положительное") << ")\n";
    std::cout << "Порядок (E): " << exponent_bits << " (смещенный) -> " << exponent_val << " (реальный)\n";
    std::cout << "Мантисса (F): " << to_binary(fraction_bits, 52) << "\n\n";

    if (exponent_bits == 0) {
        std::cout << "Тип: Субнормальное число (или ноль) \n";
    } else if (exponent_bits == 2047) {
        if (fraction_bits == 0) std::cout << "Тип: Бесконечность\n";
        else std::cout << "Тип: NaN (Not a Number)\n";
    } else {
        std::cout << "Тип: Нормализованное число\n";
        std::cout << "Скрытая единица: 1." << to_binary(fraction_bits, 52) << " * 2^" << exponent_val << "\n";
    }
}

int main() {
    std::cout << std::setprecision(17);
    
    inspect_double(0.5);
    inspect_double(0.125);
    inspect_double(0.1);
    inspect_double(0.2);
    inspect_double(0.3);

    double x = 0.1;
    std::cout << "\nСоседи числа 0.1 (nextafter) \n";
    double next_up = std::nextafter(x, 1.0);
    double next_down = std::nextafter(x, 0.0);
    std::cout << "Предыдущее: " << next_down << "\n";
    std::cout << "Текущее: " << x << "\n";
    std::cout << "Следующее: " << next_up << "\n";

    return 0;
}