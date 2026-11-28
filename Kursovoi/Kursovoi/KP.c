/*
 * Курсовой проект «Разработка программы табулирования функции»
 * Подзадача 1
 * Вариант 22
 * бИД-261
 * Орлова Эльвира Эдуардовна
 * Функции:
 *
 * Y(x) = cos(sin(5 * pi * x)) / x - cos(pi * x)
 *
 *        | (|x| / (1 + x^2)) * e^(-2x),  если x < 0
 * V(x) = | sqrt(1 + x^2),                если 0 <= x < 1
 *        | (1 + sin(x)) / (1 + x) + 3x,  если x >= 1
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define PI 3.14159265358979323846  /* число пи */
#define ZERO_TOL 1e-9 /* порог близости к нулю */
#define MAX_ARG_EXP 350.0 /* предел x для exp(-2x) */
#define SCREEN_COLS 65  /* ширина области графика */
#define ROWS_LIMIT 200 /* максимум строк в таблице */
#define FIXED_COUNT 10 /* фиксированное число точек (n=10) */

/* Прототипы пользовательских функций */
double F_Y(double x);
double F_V(double x);
int validate_F_Y(double x);
int validate_F_V(double x);

int clear_stdin();
int read_double(const char* prompt, double* out_val);
int read_int(const char* prompt, int* out_val);
int select_function();
int print_calc_row(int func_id, double x);

int run_single_point(int func_id);
int run_tabulation(int func_id);
int run_graph_for(int func_id);
int setup_grid(double* xn, double* xk, double* h, int* start_idx, int* end_idx);

int run_custom_set();
int run_fixed_ten();
int run_random_interval();


int main()
{
    int menu_item;
    int graph_choice;

    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    while (1)
    {
        printf("\n                ГЛАВНОЕ МЕНЮ                \n");
        printf("1. Найти значение функции F_Y(x) при заданном x\n");
        printf("2. Найти значение функции F_V(x) при заданном x\n");
        printf("3. Вычислить таблицу значений F_Y(x) на промежутке\n");
        printf("4. Вычислить таблицу значений F_V(x) на промежутке\n");
        printf("5. Построить график выбранной функции F_Y(x) или F_V(x)\n");
        printf("6. Расчет значений функции для заданного набора x\n");
        printf("7. Расчет от x_min с шагом dx для 10 значений (n=10)\n");
        printf("8. Расчет для N случайных значений на интервале (x_min, x_max)\n");
        printf("9. Завершение работы\n\n");

        if (!read_int("Выберите пункт меню (1-9): ", &menu_item))
        {
            return 0;
        }

        switch (menu_item)
        {
        case 1:
            run_single_point(1);
            break;

        case 2:
            run_single_point(2);
            break;

        case 3:
            run_tabulation(1);
            break;

        case 4:
            run_tabulation(2);
            break;

        case 5:
            graph_choice = select_function();
            if (graph_choice != 0)
            {
                run_graph_for(graph_choice);
            }
            break;

        case 6:
            run_custom_set();
            break;

        case 7:
            run_fixed_ten();
            break;

        case 8:
            run_random_interval();
            break;

        case 9:
            printf("Работа программы завершена.\n");
            return 0;

        default:
            printf("Ошибка: пункта %d нет в меню.\n", menu_item);
            break;
        }
    }
}

double F_Y(double x)
{
    return cos(sin(5.0 * PI * x)) / x - cos(PI * x);
}

int validate_F_Y(double x)
{
    if (fabs(x) < ZERO_TOL)
    {
        return 1;
    }

    return 0;
}

double F_V(double x)
{
    if (x < 0.0)
    {
        return (fabs(x) / (1.0 + x * x)) * exp(-2.0 * x);
    }
    else if (x < 1.0)
    {
        return sqrt(1.0 + x * x);
    }
    else
    {
        return (1.0 + sin(x)) / (1.0 + x) + 3.0 * x;
    }
}

int validate_F_V(double x)
{
    if (x < -MAX_ARG_EXP)
    {
        return 2;
    }

    return 0;
}

int clear_stdin()
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }

    return 0;
}

int read_int(const char* prompt, int* out_val)
{
    int status;

    while (1)
    {
        printf("%s", prompt);
        status = scanf("%d", out_val);

        if (status == EOF)
        {
            return 0;
        }

        if (status == 1)
        {
            clear_stdin();
            return 1;
        }

        printf("Некорректный ввод. Ожидается целое число.\n");
        clear_stdin();
    }
}

int read_double(const char* prompt, double* out_val)
{
    int status;

    while (1)
    {
        printf("%s", prompt);
        status = scanf("%lf", out_val);

        if (status == EOF)
        {
            return 0;
        }

        if (status == 1)
        {
            clear_stdin();
            return 1;
        }

        printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
        clear_stdin();
    }
}

int select_function()
{
    int choice;

    if (!read_int("Выберите функцию (1 - F_Y(x), 2 - F_V(x)): ", &choice))
    {
        return 0;
    }

    if (choice != 1 && choice != 2)
    {
        printf("Ошибка: нужно выбрать 1 или 2.\n");
        return 0;
    }

    return choice;
}

int print_calc_row(int func_id, double x)
{
    double y;
    int err;

    err = (func_id == 1) ? validate_F_Y(x) : validate_F_V(x);

    if (err == 1)
    {
        printf("| %12.4f | %18s |\n", x, "деление на 0");
        return 0;
    }
    else if (err == 2)
    {
        printf("| %12.4f | %18s |\n", x, "переполнение");
        return 0;
    }

    y = (func_id == 1) ? F_Y(x) : F_V(x);
    printf("| %12.4f | %18.6f |\n", x, y);
    return 1;
}

int run_single_point(int func_id)
{
    double x;
    double res;
    int err;

    if (!read_double("Введите значение аргумента x: ", &x))
    {
        return 0;
    }

    if (func_id == 1)
    {
        err = validate_F_Y(x);
        if (err == 1)
        {
            printf("Ошибка ОДЗ: при x = %g происходит деление на 0.\n", x);
            return 0;
        }

        res = F_Y(x);
        printf("F_Y(%.6f) = %.6f\n", x, res);
    }
    else
    {
        err = validate_F_V(x);
        if (err == 2)
        {
            printf("Ошибка точности: при x = %g значение exp(-2x) выходит за пределы double.\n", x);
            return 0;
        }

        res = F_V(x);
        printf("F_V(%.6f) = %.6f\n", x, res);
    }

    return 1;
}

int setup_grid(double* xn, double* xk, double* h, int* start_idx, int* end_idx)
{
    int interval_kind;
    int total_steps;
    double last_x;

    printf("\nВыберите вид промежутка:\n");
    printf("1 - отрезок [xn, xk]\n");
    printf("2 - интервал (xn, xk)\n");
    printf("3 - полуинтервал [xn, xk)\n");
    printf("4 - полуинтервал (xn, xk]\n");

    if (!read_int("Вид промежутка (1-4): ", &interval_kind))
    {
        return 0;
    }

    if (interval_kind < 1 || interval_kind > 4)
    {
        printf("Ошибка: выберите номер от 1 до 4.\n");
        return 0;
    }

    if (!read_double("Введите начало промежутка xn: ", xn))
    {
        return 0;
    }

    if (!read_double("Введите конец промежутка xk: ", xk))
    {
        return 0;
    }

    if (!read_double("Введите шаг h (> 0): ", h))
    {
        return 0;
    }

    if (*xn >= *xk)
    {
        printf("Ошибка: начало промежутка xn должно быть строго меньше xk.\n");
        return 0;
    }

    if (*h <= 0.0)
    {
        printf("Ошибка: шаг h должен быть положительным.\n");
        return 0;
    }

    total_steps = (int)floor((*xk - *xn) / *h + ZERO_TOL);
    if (total_steps > ROWS_LIMIT)
    {
        printf("Ошибка: количество точек превышает %d. Увеличьте шаг h.\n", ROWS_LIMIT);
        return 0;
    }

    *start_idx = (interval_kind == 1 || interval_kind == 3) ? 0 : 1;

    *end_idx = total_steps;
    last_x = *xn + (*end_idx) * (*h);

    if ((interval_kind == 2 || interval_kind == 3) && fabs(last_x - *xk) < ZERO_TOL)
    {
        (*end_idx)--;
    }

    if (*start_idx > *end_idx)
    {
        printf("На выбранном промежутке нет ни одной точки с заданным шагом.\n");
        return 0;
    }

    return 1;
}

int run_tabulation(int func_id)
{
    double xn;
    double xk;
    double h;
    double x;
    int start_idx;
    int end_idx;
    int i;

    if (!setup_grid(&xn, &xk, &h, &start_idx, &end_idx))
    {
        return 0;
    }

    printf("\n+--------------+--------------------+\n");
    printf("|      x       |      %s       |\n", (func_id == 1) ? "F_Y(x)" : "F_V(x)");
    printf("+--------------+--------------------+\n");

    for (i = start_idx; i <= end_idx; i++)
    {
        x = xn + i * h;
        print_calc_row(func_id, x);
    }

    printf("+--------------+--------------------+\n");
    return 1;
}

int run_graph_for(int func_id)
{
    double xn;
    double xk;
    double h;
    double x;
    double y;
    double min_y = 0.0;
    double max_y = 0.0;
    int start_idx;
    int end_idx;
    int i;
    int pos;
    int err;
    int has_valid = 0;
    int zero_col = -1;
    int val_col;

    if (!setup_grid(&xn, &xk, &h, &start_idx, &end_idx))
    {
        return 0;
    }

    for (i = start_idx; i <= end_idx; i++)
    {
        x = xn + i * h;
        err = (func_id == 1) ? validate_F_Y(x) : validate_F_V(x);

        if (err != 0)
        {
            continue;
        }

        y = (func_id == 1) ? F_Y(x) : F_V(x);
        if (fabs(y) > 1e4)
        {
            continue;
        }

        if (!has_valid)
        {
            min_y = y;
            max_y = y;
            has_valid = 1;
        }
        else
        {
            if (y < min_y)
            {
                min_y = y;
            }

            if (y > max_y)
            {
                max_y = y;
            }
        }
    }

    if (!has_valid)
    {
        printf("Невозможно построить график: нет корректных значений на участке.\n");
        return 0;
    }

    if (fabs(max_y - min_y) < ZERO_TOL)
    {
        min_y -= 1.0;
        max_y += 1.0;
    }

    if (min_y <= 0.0 && max_y >= 0.0)
    {
        zero_col = (int)((0.0 - min_y) / (max_y - min_y) * (SCREEN_COLS - 1) + 0.5);
    }

    printf("\nГрафик %s (ось X вниз, ось Y вправо):\n", (func_id == 1) ? "F_Y(x)" : "F_V(x)");
    printf("Масштаб по Y: [%.3f ; %.3f]\n\n", min_y, max_y);

    for (i = start_idx; i <= end_idx; i++)
    {
        x = xn + i * h;
        printf("%8.3f |", x);

        err = (func_id == 1) ? validate_F_Y(x) : validate_F_V(x);
        if (err != 0)
        {
            printf("  [точка вне ОДЗ]\n");
            continue;
        }

        y = (func_id == 1) ? F_Y(x) : F_V(x);
        if (fabs(y) > 1e4)
        {
            printf("  [выход за масштаб графика]\n");
            continue;
        }

        val_col = (int)((y - min_y) / (max_y - min_y) * (SCREEN_COLS - 1) + 0.5);

        for (pos = 0; pos < SCREEN_COLS; pos++)
        {
            if (pos == val_col)
            {
                putchar('*');
            }
            else if (pos == zero_col)
            {
                putchar('|');
            }
            else
            {
                putchar(' ');
            }
        }

        printf(" (%.3f)\n", y);
    }

    return 1;
}

int run_custom_set()
{
    int func_id;
    int count;
    int i;
    double x;

    func_id = select_function();
    if (func_id == 0)
    {
        return 0;
    }

    if (!read_int("Введите количество значений в наборе (1-200): ", &count))
    {
        return 0;
    }

    if (count < 1 || count > ROWS_LIMIT)
    {
        printf("Ошибка: количество значений должно быть от 1 до %d.\n", ROWS_LIMIT);
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        printf("\nВведите x[%d]: ", i + 1);
        if (!read_double("", &x))
        {
            return 0;
        }

        if (func_id == 1)
        {
            if (validate_F_Y(x) == 1)
            {
                printf("Ошибка ОДЗ: при x = %g происходит деление на 0.\n", x);
            }
            else
            {
                printf("F_Y(%.4f) = %.6f\n", x, F_Y(x));
            }
        }
        else
        {
            if (validate_F_V(x) == 2)
            {
                printf("Ошибка точности: переполнение при x = %g.\n", x);
            }
            else
            {
                printf("F_V(%.4f) = %.6f\n", x, F_V(x));
            }
        }
    }

    return 1;
}

int run_fixed_ten()
{
    int func_id;
    int i;
    double x_min;
    double dx;
    double x;

    func_id = select_function();
    if (func_id == 0)
    {
        return 0;
    }

    if (!read_double("Введите начальное значение x_min: ", &x_min))
    {
        return 0;
    }

    if (!read_double("Введите шаг dx (dx != 0): ", &dx))
    {
        return 0;
    }

    if (fabs(dx) < ZERO_TOL)
    {
        printf("Ошибка: шаг dx не должен быть равен 0.\n");
        return 0;
    }

    printf("\nТаблица 10 значений %s:\n", (func_id == 1) ? "F_Y(x)" : "F_V(x)");
    printf("+--------------+--------------------+\n");
    printf("|      x       |      %s       |\n", (func_id == 1) ? "F_Y(x)" : "F_V(x)");
    printf("+--------------+--------------------+\n");

    for (i = 0; i < FIXED_COUNT; i++)
    {
        x = x_min + i * dx;
        print_calc_row(func_id, x);
    }

    printf("+--------------+--------------------+\n");
    return 1;
}

int run_random_interval()
{
    int func_id;
    int n_count;
    int i;
    double x_min;
    double x_max;
    double ratio;
    double x;

    func_id = select_function();
    if (func_id == 0)
    {
        return 0;
    }

    if (!read_int("Введите количество случайных точек N (1-200): ", &n_count))
    {
        return 0;
    }

    if (n_count < 1 || n_count > ROWS_LIMIT)
    {
        printf("Ошибка: N должно быть от 1 до %d.\n", ROWS_LIMIT);
        return 0;
    }

    if (!read_double("Введите левую границу x_min: ", &x_min))
    {
        return 0;
    }

    if (!read_double("Введите правую границу x_max: ", &x_max))
    {
        return 0;
    }

    if (x_min >= x_max)
    {
        printf("Ошибка: x_min должно быть строго меньше x_max.\n");
        return 0;
    }

    printf("\nСлучайные точки на интервале (%.4f, %.4f):\n", x_min, x_max);
    printf("+--------------+--------------------+\n");
    printf("|      x       |      %s       |\n", (func_id == 1) ? "F_Y(x)" : "F_V(x)");
    printf("+--------------+--------------------+\n");

    for (i = 0; i < n_count; i++)
    {
        ratio = ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
        x = x_min + ratio * (x_max - x_min);
        print_calc_row(func_id, x);
    }

    printf("+--------------+--------------------+\n");
    return 1;
}
