#include <iostream>
#include <iomanip>
#include <cmath>

int main() {
    std::cout << std::setprecision(17);

    //Опыт 1 (вычисление sqrt(1 + x) - 1)
    std::cout << "Опыт 1. Вычисление sqrt(1 + x) - 1\n";
    for (double x = 1e-1; x >= 1e-16; x /= 10.0) {
        double bad = std::sqrt(1.0 + x) - 1.0;   
        double good = x / (std::sqrt(1.0 + x) + 1.0);
        std::cout << "x: " << x << "\n";
        std::cout << "Плохая формула: " << bad << "\n";
        std::cout << "Хорошая формула: " << good << "\n\n";
    }

    //Опыт 2 (вычисление e^x - 1)
    std::cout << "Опыт 2: Вычисление exp(x) - 1\n";
    for (double x = 1e-1; x >= 1e-16; x /= 10.0) {
        double bad = std::exp(x) - 1.0;
        double good = std::expm1(x);
        std::cout << "x: " << x << "\n";
        std::cout << "exp(x) - 1: " << bad << "\n";
        std::cout << "expm1(x): " << good << "\n\n";
    }

    //Опыт 3 (вычисление log(1 + x))
    std::cout << "Опыт 3: Вычисление log(1 + x) \n";
    for (double x = 1e-1; x >= 1e-16; x /= 10.0) {
        double bad = std::log(1.0 + x);
        double good = std::log1p(x);
        std::cout << "x: " << x << "\n";
        std::cout << "log(1 + x): " << bad << "\n";
        std::cout << "log1p(x): " << good << "\n";
    }

    return 0;
}