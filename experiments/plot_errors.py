import numpy as np
import matplotlib.pyplot as plt

# Значения x (от 10^-1 до 10^-16)
x_vals = np.logspace(-1, -16, 100)
x_vals = x_vals[x_vals > 0] # Защита от нуля

# --- График 1: sqrt(1+x) - 1 ---
# "Плохая" формула (считаем в double, как в C++)
bad_sqrt = np.sqrt(1 + x_vals) - 1

# "Хорошая" формула
good_sqrt = x_vals / (np.sqrt(1 + x_vals) + 1)

# "Точный" ответ (разложение в ряд Тейлора: x/2 - x^2/8 + ...)
exact_sqrt = x_vals / 2 - (x_vals**2) / 8 

# Считаем относительную ошибку
err_bad_sqrt = np.abs(bad_sqrt - exact_sqrt) / np.abs(exact_sqrt)
err_good_sqrt = np.abs(good_sqrt - exact_sqrt) / np.abs(exact_sqrt)

plt.figure(figsize=(10, 5))
plt.loglog(x_vals, err_bad_sqrt, label='Плохая: sqrt(1+x) - 1', color='red', linewidth=2)
plt.loglog(x_vals, err_good_sqrt, label='Хорошая: x / (sqrt(1+x) + 1)', color='green', linewidth=2)
plt.xlabel('Значение x')
plt.ylabel('Относительная ошибка')
plt.title('Потеря точности при вычислении sqrt(1+x) - 1')
plt.grid(True, which="both", ls="--")
plt.legend()
plt.gca().invert_xaxis() # Чтобы x убывал слева направо
plt.savefig('sqrt_error_plot.png', dpi=300)
plt.show()

# --- График 2: exp(x) - 1 ---
# "Плохая" формула
bad_exp = np.exp(x_vals) - 1
# "Хорошая" (встроенная)
good_exp = np.expm1(x_vals)

# Точное значение (Тейлор: x + x^2/2 + ...)
exact_exp = x_vals + (x_vals**2) / 2

err_bad_exp = np.abs(bad_exp - exact_exp) / np.abs(exact_exp)
err_good_exp = np.abs(good_exp - exact_exp) / np.abs(exact_exp)

plt.figure(figsize=(10, 5))
plt.loglog(x_vals, err_bad_exp, label='Плохая: exp(x) - 1', color='red', linewidth=2)
plt.loglog(x_vals, err_good_exp, label='Хорошая: expm1(x)', color='green', linewidth=2)
plt.xlabel('Значение x')
plt.ylabel('Относительная ошибка')
plt.title('Потеря точности при вычислении exp(x) - 1')
plt.grid(True, which="both", ls="--")
plt.legend()
plt.gca().invert_xaxis() 
plt.savefig('exp_error_plot.png', dpi=300)
plt.show()