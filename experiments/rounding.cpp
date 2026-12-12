#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

int main() {
    std::cout << std::setprecision(20);

    //Опыт 1 (соседи числа 1.0)
    std::cout << "Опыт 1. Соседи числа 1.0 \n";
    double one = 1.0;
    double next_up = std::nextafter(one, 2.0);
    double next_down = std::nextafter(one, 0.0);
    
    std::cout << "Предыдущее: " << next_down << "\n";
    std::cout << "Текущее:    " << one << "\n";
    std::cout << "Следующее:  " << next_up << "\n";
    std::cout << "Разница (ULP): " << (next_up - one) << "\n\n";

    //Опыт 2 (понятия u и epsilon)
    std::cout << "Опыт 2: Понятия u и epsilon \n";
    double u = std::numeric_limits<double>::epsilon() / 2.0;
    double eps = std::numeric_limits<double>::epsilon();
    
    std::cout << "Машинное эпсилон (eps = 2^-52): " << eps << "\n";
    std::cout << "Половина эпсилон (u = 2^-53):   " << u << "\n\n";

    //Опыт 3 (правило ties-to-even)
    std::cout << "Опыт 3: Правило ties-to-even \n";
    double middle = 1.0 + u; 
    std::cout << "1.0 + 2^-53 = " << middle << "\n";
    std::cout << "(Оно округлилось к 1.0, так как 1.0 - четное)\n\n";

    double middle2 = next_up + u; 
    std::cout << "1.0 + 2^-52 + 2^-53 = " << middle2 << "\n";
    std::cout << "(Округлилось вверх, так как следующее число четное)\n\n";

    return 0;
}