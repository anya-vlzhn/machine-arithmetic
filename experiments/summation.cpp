#include <iostream>
#include <iomanip>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>

int main() {
    std::cout << std::setprecision(17);

    const size_t N = 10'000'000;
    std::vector<double> data(N);
    for (size_t i = 0; i < N / 2; ++i) data[i] = 1e16;
    for (size_t i = N / 2; i < N; ++i) data[i] = 1.0;

    std::cout << "Сравнение способов суммирования\n";
    std::cout << "Количество элементов: " << N << "\n\n";

    //Эталон (контроль) - счёт в long double
    long double exact_sum = 0.0L;
    for (double x : data) exact_sum += x;
    std::cout << "Эталон: " << (double)exact_sum << "\n";

    //Способ 1. Обычная последовательная сумма (слева направо)
    double sum_seq = 0.0;
    for (double x : data) sum_seq += x;
    std::cout << "Последовательная сумма: " << sum_seq << "\n";

    //Способ 2. В обратном порядке (справа налево)
    double sum_rev = 0.0;
    for (auto it = data.rbegin(); it != data.rend(); ++it) sum_rev += *it;
    std::cout << "В обратном порядке: " << sum_rev << "\n";

    //Способ 3. Попарное суммирование
    std::vector<double> temp = data;
    while (temp.size() > 1) {
        for (size_t i = 0; i < temp.size() / 2; ++i) {
            temp[i] = temp[2 * i] + temp[2 * i + 1];
        }
        temp.resize(temp.size() / 2);
    }
    double sum_pair = temp[0];
    std::cout << "Попарное суммирование: " << sum_pair << "\n";

    //Способ 4. Компенсированное суммирование (алгоритм Кэхэна)
    double sum_kahan = 0.0;
    double c = 0.0;
    for (double x : data) {
        double y = x - c;
        double t = sum_kahan + y;
        c = (t - sum_kahan) - y;
        sum_kahan = t;
    }
    std::cout << "Алгоритм Кэхэна: " << sum_kahan << "\n";

    return 0;
}