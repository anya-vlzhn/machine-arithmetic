#include <iostream>
#include <iomanip>
#include <cstdint>
#include <limits>
#include <string>
#include <cstring>

template <typename T>
void print_bytes(const T& value, const std::string& label) {
    std::cout << label << ": ";
    unsigned char bytes[sizeof(T)];
    std::memcpy(bytes, &value, sizeof(T));
    
    for (size_t i = 0; i < sizeof(T); ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') 
                  << static_cast<int>(bytes[i]) << " ";
    }
    std::cout << std::dec << "\n";
}

int main() {
    //Опыт 1 (размеры типов и границ)
    std::cout << "Опыт 1. Размеры типов и границы \n";
    std::cout << "Размер int: " << sizeof(int) << " байт\n";
    std::cout << "Размер int16_t: " << sizeof(int16_t) << " байт\n";
    std::cout << "Максимальный int: " << std::numeric_limits<int>::max() << "\n\n";

    //Опыт 2 (порядок байтов)
    std::cout << "Опыт 2. Порядок байтов \n";
    uint32_t val = 0x01020304;
    print_bytes(val, "Байты числа 0x01020304");
    std::cout << "(Если вывод '04 03 02 01', значит у вас Little-endian)\n\n";
    
    //Опыт 3 (дополнительный код)
    std::cout << "Опыт 3. Дополнительный код \n";
    int8_t neg_five = -5;
    int8_t pos_five = 5;
    print_bytes(pos_five, "Число +5 в памяти");
    print_bytes(neg_five, "Число -5 в памяти");
    std::cout << "(Отрицательное число хранится в дополнительном коде: инверсия + 1)\n\n";

    //Опыт 4 (арифметика беззнаковых по модулю)
    std::cout << "Опыт 4. Арифметика беззнаковых по модулю \n";
    uint8_t u8 = 255;
    std::cout << "Изначально: " << static_cast<int>(u8) << "\n";
    u8 = u8 + 1;
    std::cout << "После +1: " << static_cast<int>(u8) << " (произошло переполнение, обнуление)\n";

    return 0;
}