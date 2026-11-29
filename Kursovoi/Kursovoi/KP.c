/*
 * Курсовой проект «Разработка программы табулирования функции»
 * Подзадача 1, Подзадача 2 и Подзадача 3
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

#define PI 3.14159265358979323846 /* число пи */
#define ZERO_TOL 1e-9 /* порог близости к нулю */
#define MAX_ARG_EXP 350.0 /* предел x для exp(-2x) */
#define SCREEN_COLS 65 /* ширина области графика */
#define ROWS_LIMIT 200 /* максимум строк в таблице */
#define FIXED_COUNT 10 /* фиксированное число точек (n=10) */

/* Прототипы функций */
double F_Y(double x);
double F_V(double x);
int validate_F_Y(double x);
int validate_F_V(double x);

int clear_stdin();

double calc_single_point(double (*f)(double), double x);

int calc_grid_bounds(double xn, double xk, double h, int interval_kind, int* out_start_idx, int* out_end_idx);

double calc_grid_point(double xn, double h, int idx);

int calc_graph_bounds(double (*f)(double), int (*validate)(double), double xn, double h, int start_idx, int end_idx, double* out_min_y, double* out_max_y, int* out_zero_col);

int calc_val_column(double y, double min_y, double max_y);

double calc_step_point(double x_min, double dx, int idx);

double calc_random_point(double x_min, double x_max);


int calc_max_on_grid(double (*f)(double), int (*validate)(double), double xn, double h, int start_idx, int end_idx, double* out_max_x, double* out_max_y);

int find_arg_by_value(double (*f)(double), int (*validate)(double), double xn, double h, int start_idx, int end_idx, double target_y, double eps, double* out_found_x, double* out_found_y);

int compress_consecutive(double* arr, int n);

int main()
{
    int menu_item;
    int func_choice;
    int status;

    double (*selected_f)(double) = NULL;
    int (*selected_val)(double) = NULL;
    const char* func_name = NULL;

    double xn, xk, h;
    int start_idx, end_idx;
    char left_br = '[';
    char right_br = ']';

    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    while (1)
    {
        printf("\n               ГЛАВНОЕ МЕНЮ               \n");
        printf("--- Подзадача 1 ---\n");
        printf("1. Найти значение функции при заданном x\n");
        printf("2. Вычислить таблицу значений функции на промежутке\n");
        printf("3. Построить график функции на промежутке\n");
        printf("--- Подзадача 2 ---\n");
        printf("4. Расчет значений функции для заданного набора x\n");
        printf("5. Расчет от x_min с шагом dx для 10 значений (n=10)\n");
        printf("6. Расчет для N случайных значений на интервале (x_min, x_max)\n");
        printf("--- Подзадача 3 ---\n");
        printf("7. Считывание значения аргумента из файла (input.txt)\n");
        printf("8. Вывод таблицы значений в файл (output.txt)\n");
        printf("9. Определение максимального значения из вычисленных значений функции\n");
        printf("10. Линейный поиск аргумента при заданном значении функции\n");
        printf("11. Индивидуальное задание (удаление одинаковых подряд элементов)\n");
        printf("12. Завершение работы\n\n");

        while (1)
        {
            printf("Выберите пункт меню (1-12): ");
            status = scanf("%d", &menu_item);
            if (status == EOF)
            {
                return 0;
            }
            clear_stdin();
            if (status == 1)
            {
                break;
            }
            printf("Некорректный ввод. Ожидается целое число.\n");
        }

        if (menu_item == 12)
        {
            printf("Работа программы завершена.\n");
            return 0;
        }

        if (menu_item < 1 || menu_item > 12)
        {
            printf("Ошибка: пункта %d нет в меню.\n", menu_item);
            continue;
        }

        if (menu_item != 11)
        {
            while (1)
            {
                printf("Выберите функцию (1 - F_Y(x), 2 - F_V(x)): ");
                status = scanf("%d", &func_choice);
                if (status == EOF)
                {
                    return 0;
                }
                clear_stdin();
                if (status == 1)
                {
                    break;
                }
                printf("Некорректный ввод. Ожидается целое число.\n");
            }

            if (func_choice == 1)
            {
                selected_f = F_Y;
                selected_val = validate_F_Y;
                func_name = "F_Y(x)";
            }
            else if (func_choice == 2)
            {
                selected_f = F_V;
                selected_val = validate_F_V;
                func_name = "F_V(x)";
            }
            else
            {
                printf("Ошибка: нужно выбрать 1 или 2.\n");
                continue;
            }
        }

        if (menu_item == 2 || menu_item == 3 || menu_item == 8 || menu_item == 9 || menu_item == 10)
        {
            int interval_kind;
            int grid_status;

            printf("\nВыберите вид промежутка:\n");
            printf("1 - отрезок [xn, xk]\n");
            printf("2 - интервал (xn, xk)\n");
            printf("3 - полуинтервал [xn, xk)\n");
            printf("4 - полуинтервал (xn, xk]\n");

            while (1)
            {
                printf("Вид промежутка (1-4): ");
                status = scanf("%d", &interval_kind);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается целое число.\n");
            }

            if (interval_kind < 1 || interval_kind > 4)
            {
                printf("Ошибка: выберите номер от 1 до 4.\n");
                continue;
            }

            left_br = (interval_kind == 1 || interval_kind == 3) ? '[' : '(';
            right_br = (interval_kind == 1 || interval_kind == 4) ? ']' : ')';

            while (1)
            {
                printf("Введите начало промежутка xn: ");
                status = scanf("%lf", &xn);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            while (1)
            {
                printf("Введите конец промежутка xk: ");
                status = scanf("%lf", &xk);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            while (1)
            {
                printf("Введите шаг h (> 0): ");
                status = scanf("%lf", &h);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            grid_status = calc_grid_bounds(xn, xk, h, interval_kind, &start_idx, &end_idx);

            if (grid_status == -1)
            {
                printf("Ошибка: начало промежутка xn должно быть строго меньше xk.\n");
                continue;
            }
            if (grid_status == -2)
            {
                printf("Ошибка: шаг h должен быть положительным.\n");
                continue;
            }
            if (grid_status == -3)
            {
                printf("Ошибка: количество точек превышает %d. Увеличьте шаг h.\n", ROWS_LIMIT);
                continue;
            }
            if (grid_status == -4)
            {
                printf("На выбранном промежутке нет ни одной точки с заданным шагом.\n");
                continue;
            }
        }

        switch (menu_item)
        {
            /* ПОДЗАДАЧА 1 */
        case 1:
        {
            double x, res;
            int err;

            while (1)
            {
                printf("Введите значение аргумента x: ");
                status = scanf("%lf", &x);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            err = selected_val(x);
            if (err == 1)
            {
                printf("Ошибка ОДЗ: при x = %g происходит деление на 0.\n", x);
                break;
            }
            if (err == 2)
            {
                printf("Ошибка точности: при x = %g значение exp(-2x) выходит за пределы double.\n", x);
                break;
            }

            res = calc_single_point(selected_f, x);
            printf("%s при x = %.6f: %.6f\n", func_name, x, res);
            break;
        }

        case 2:
        {
            int i, err;
            double x, y;

            printf("\n+--------------+--------------------+\n");
            printf("|      x       |      %s       |\n", func_name);
            printf("+--------------+--------------------+\n");

            for (i = start_idx; i <= end_idx; i++)
            {
                x = calc_grid_point(xn, h, i);
                err = selected_val(x);

                if (err == 1)
                {
                    printf("| %12.4f | %18s |\n", x, "деление на 0");
                }
                else if (err == 2)
                {
                    printf("| %12.4f | %18s |\n", x, "переполнение");
                }
                else
                {
                    y = calc_single_point(selected_f, x);
                    printf("| %12.4f | %18.6f |\n", x, y);
                }
            }

            printf("+--------------+--------------------+\n");
            break;
        }

        case 3:
        {
            double min_y = 0.0;
            double max_y = 0.0;
            int zero_col = -1;
            int valid_count;
            int i, pos, err, val_col;
            double x, y;

            valid_count = calc_graph_bounds(selected_f, selected_val, xn, h, start_idx, end_idx,
                &min_y, &max_y, &zero_col);

            if (valid_count == 0)
            {
                printf("Невозможно построить график: нет корректных значений на участке.\n");
                break;
            }

            printf("\nГрафик %s (ось X вниз, ось Y вправо):\n", func_name);
            printf("Масштаб по Y: [%.3f ; %.3f]\n\n", min_y, max_y);

            for (i = start_idx; i <= end_idx; i++)
            {
                x = calc_grid_point(xn, h, i);
                printf("%8.3f |", x);

                err = selected_val(x);
                if (err != 0)
                {
                    printf("  [точка вне ОДЗ]\n");
                    continue;
                }

                y = calc_single_point(selected_f, x);
                if (fabs(y) > 1e4)
                {
                    printf("  [выход за масштаб графика]\n");
                    continue;
                }

                val_col = calc_val_column(y, min_y, max_y);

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
            break;
        }

        /* ПОДЗАДАЧА 2 */
        case 4:
        {
            int count, i, err;
            double x, y;

            while (1)
            {
                printf("Введите количество значений в наборе (1-200): ");
                status = scanf("%d", &count);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается целое число.\n");
            }

            if (count < 1 || count > ROWS_LIMIT)
            {
                printf("Ошибка: количество значений должно быть от 1 до %d.\n", ROWS_LIMIT);
                break;
            }

            for (i = 0; i < count; i++)
            {
                while (1)
                {
                    printf("\nВведите x[%d]: ", i + 1);
                    status = scanf("%lf", &x);
                    if (status == EOF) return 0;
                    clear_stdin();
                    if (status == 1) break;
                    printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
                }

                err = selected_val(x);
                if (err == 1)
                {
                    printf("Ошибка ОДЗ: при x = %g происходит деление на 0.\n", x);
                }
                else if (err == 2)
                {
                    printf("Ошибка точности: переполнение при x = %g.\n", x);
                }
                else
                {
                    y = calc_single_point(selected_f, x);
                    printf("%s при x = %.4f: %.6f\n", func_name, x, y);
                }
            }
            break;
        }

        case 5:
        {
            int i, err;
            double x_min, dx, x, y;

            while (1)
            {
                printf("Введите начальное значение x_min: ");
                status = scanf("%lf", &x_min);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            while (1)
            {
                printf("Введите шаг dx (dx != 0): ");
                status = scanf("%lf", &dx);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            if (fabs(dx) < ZERO_TOL)
            {
                printf("Ошибка: шаг dx не должен быть равен 0.\n");
                break;
            }

            printf("\nТаблица 10 значений %s:\n", func_name);
            printf("+--------------+--------------------+\n");
            printf("|      x       |      %s       |\n", func_name);
            printf("+--------------+--------------------+\n");

            for (i = 0; i < FIXED_COUNT; i++)
            {
                x = calc_step_point(x_min, dx, i);
                err = selected_val(x);

                if (err == 1)
                {
                    printf("| %12.4f | %18s |\n", x, "деление на 0");
                }
                else if (err == 2)
                {
                    printf("| %12.4f | %18s |\n", x, "переполнение");
                }
                else
                {
                    y = calc_single_point(selected_f, x);
                    printf("| %12.4f | %18.6f |\n", x, y);
                }
            }

            printf("+--------------+--------------------+\n");
            break;
        }

        case 6:
        {
            int n_count, i, err;
            double x_min, x_max, x, y;

            while (1)
            {
                printf("Введите количество случайных точек N (1-200): ");
                status = scanf("%d", &n_count);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается целое число.\n");
            }

            if (n_count < 1 || n_count > ROWS_LIMIT)
            {
                printf("Ошибка: N должно быть от 1 до %d.\n", ROWS_LIMIT);
                break;
            }

            while (1)
            {
                printf("Введите левую границу x_min: ");
                status = scanf("%lf", &x_min);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            while (1)
            {
                printf("Введите правую границу x_max: ");
                status = scanf("%lf", &x_max);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            if (x_min >= x_max)
            {
                printf("Ошибка: x_min должно быть строго меньше x_max.\n");
                break;
            }

            printf("\nСлучайные точки на интервале (%.4f, %.4f):\n", x_min, x_max);
            printf("+--------------+--------------------+\n");
            printf("|      x       |      %s       |\n", func_name);
            printf("+--------------+--------------------+\n");

            for (i = 0; i < n_count; i++)
            {
                x = calc_random_point(x_min, x_max);
                err = selected_val(x);

                if (err == 1)
                {
                    printf("| %12.4f | %18s |\n", x, "деление на 0");
                }
                else if (err == 2)
                {
                    printf("| %12.4f | %18s |\n", x, "переполнение");
                }
                else
                {
                    y = calc_single_point(selected_f, x);
                    printf("| %12.4f | %18.6f |\n", x, y);
                }
            }

            printf("+--------------+--------------------+\n");
            break;
        }

        /* ПОДЗАДАЧА 3 */
        case 7:
        {
            FILE* fin;
            double x, y;
            int err;
            int read_count = 0;

            fin = fopen("input.txt", "r");
            if (fin == NULL)
            {
                printf("Ошибка: файл input.txt не найден. Создайте input.txt и запишите в него числа.\n");
                break;
            }

            printf("\nЧтение аргументов из файла input.txt для функции %s:\n", func_name);
            printf("+--------------+--------------------+\n");
            printf("|      x       |      %s       |\n", func_name);
            printf("+--------------+--------------------+\n");

            while (fscanf(fin, "%lf", &x) == 1)
            {
                read_count++;
                err = selected_val(x);
                if (err == 1)
                {
                    printf("| %12.4f | %18s |\n", x, "деление на 0");
                }
                else if (err == 2)
                {
                    printf("| %12.4f | %18s |\n", x, "переполнение");
                }
                else
                {
                    y = calc_single_point(selected_f, x);
                    printf("| %12.4f | %18.6f |\n", x, y);
                }
            }

            printf("+--------------+--------------------+\n");
            if (!feof(fin))
            {
                printf("Предупреждение: чтение файла input.txt остановлено — встречены некорректные (нечисловые) символы.\n");
            }
            else if (read_count == 0)
            {
                printf("Предупреждение: в файле input.txt не найдено корректных чисел.\n");
            }

            fclose(fin);
            break;
        }

        case 8:
        {
            FILE* fout;
            int i, err;
            double x, y;

            fout = fopen("output.txt", "w");
            if (fout == NULL)
            {
                printf("Ошибка: не удалось открыть файл output.txt для записи.\n");
                break;
            }

            fprintf(fout, "Таблица значений %s на промежутке %c%.4f, %.4f%c с шагом %.4f:\n", func_name, left_br, xn, xk, right_br, h);
            fprintf(fout, "+--------------+--------------------+\n");
            fprintf(fout, "|      x       |      %s       |\n", func_name);
            fprintf(fout, "+--------------+--------------------+\n");

            for (i = start_idx; i <= end_idx; i++)
            {
                x = calc_grid_point(xn, h, i);
                err = selected_val(x);

                if (err == 1)
                {
                    fprintf(fout, "| %12.4f | %18s |\n", x, "деление на 0");
                }
                else if (err == 2)
                {
                    fprintf(fout, "| %12.4f | %18s |\n", x, "переполнение");
                }
                else
                {
                    y = calc_single_point(selected_f, x);
                    fprintf(fout, "| %12.4f | %18.6f |\n", x, y);
                }
            }

            fprintf(fout, "+--------------+--------------------+\n");
            fclose(fout);

            printf("Таблица успешно сохранена в файл output.txt.\n");
            break;
        }

        case 9:
        {
            double max_x = 0.0;
            double max_y = 0.0;
            int found;

            found = calc_max_on_grid(selected_f, selected_val, xn, h, start_idx, end_idx, &max_x, &max_y);

            if (!found)
            {
                printf("На заданном промежутке нет ни одной точки, входящей в ОДЗ функции %s.\n", func_name);
            }
            else
            {
                printf("\nМаксимальное значение функции %s на заданном промежутке:\n", func_name);
                printf("max %s = %.6f достигается при x = %.6f\n", func_name, max_y, max_x);
            }
            break;
        }

        case 10:
        {
            double target_y, eps;
            double found_x = 0.0;
            double found_y = 0.0;
            int found;

            while (1)
            {
                printf("Введите искомое значение функции Y_target: ");
                status = scanf("%lf", &target_y);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается конечное вещественное число.\n");
            }

            while (1)
            {
                printf("Введите точность поиска eps (> 0): ");
                status = scanf("%lf", &eps);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1 && eps > 0.0) break;
                printf("Ошибка: точность eps должна быть положительным числом.\n");
            }

            found = find_arg_by_value(selected_f, selected_val, xn, h, start_idx, end_idx,
                target_y, eps, &found_x, &found_y);

            if (!found)
            {
                printf("На заданной сетке не найдено аргумента x, для которого |%s - %.6f| <= %.6f.\n",
                    func_name, target_y, eps);
            }
            else
            {
                printf("\nНайдено значение аргумента:\n");
                printf("x = %.6f -> %s = %.6f (отклонение: %.6f)\n",
                    found_x, func_name, found_y, fabs(found_y - target_y));
            }
            break;
        }

        case 11:
        {
            int n, new_n, i;
            double* arr = NULL;

            while (1)
            {
                printf("Введите количество элементов массива N (1-%d): ", ROWS_LIMIT);
                status = scanf("%d", &n);
                if (status == EOF) return 0;
                clear_stdin();
                if (status == 1) break;
                printf("Некорректный ввод. Ожидается целое число.\n");
            }

            if (n < 1 || n > ROWS_LIMIT)
            {
                printf("Ошибка: N должно быть от 1 до %d.\n", ROWS_LIMIT);
                break;
            }

            arr = (double*)malloc((size_t)n * sizeof(double));
            if (arr == NULL)
            {
                printf("Ошибка выделения памяти.\n");
                break;
            }

            for (i = 0; i < n; i++)
            {
                while (1)
                {
                    printf("Введите элемент #%d: ", i + 1);
                    status = scanf("%lf", arr + i);
                    if (status == EOF)
                    {
                        free(arr);
                        return 0;
                    }
                    clear_stdin();
                    if (status == 1) break;
                    printf("Некорректный ввод. Ожидается вещественное число.\n");
                }
            }

            printf("\nИсходный массив (%d эл.): ", n);
            for (i = 0; i < n; i++)
            {
                printf("%.4g ", *(arr + i));
            }
            printf("\n");

            new_n = compress_consecutive(arr, n);

            printf("Массив после удаления одинаковых подряд идущих элементов (%d эл.): ", new_n);
            for (i = 0; i < new_n; i++)
            {
                printf("%.4g ", *(arr + i));
            }
            printf("\n");

            free(arr);
            break;
        }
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

double calc_single_point(double (*f)(double), double x)
{
    return f(x);
}

int calc_grid_bounds(double xn, double xk, double h, int interval_kind,
    int* out_start_idx, int* out_end_idx)
{
    int total_steps;
    double last_x;

    if (xn >= xk)
    {
        return -1;
    }

    if (h <= 0.0)
    {
        return -2;
    }

    total_steps = (int)floor((xk - xn) / h + ZERO_TOL);
    if (total_steps > ROWS_LIMIT)
    {
        return -3;
    }

    *out_start_idx = (interval_kind == 1 || interval_kind == 3) ? 0 : 1;
    *out_end_idx = total_steps;
    last_x = xn + (*out_end_idx) * h;

    if ((interval_kind == 2 || interval_kind == 3) && fabs(last_x - xk) < ZERO_TOL)
    {
        (*out_end_idx)--;
    }

    if (*out_start_idx > *out_end_idx)
    {
        return -4;
    }

    return 0;
}

double calc_grid_point(double xn, double h, int idx)
{
    return xn + idx * h;
}

int calc_graph_bounds(double (*f)(double), int (*validate)(double),
    double xn, double h, int start_idx, int end_idx,
    double* out_min_y, double* out_max_y, int* out_zero_col)
{
    int i;
    int valid_count = 0;
    double min_y = 0.0;
    double max_y = 0.0;

    for (i = start_idx; i <= end_idx; i++)
    {
        double x = xn + i * h;
        double y;

        if (validate(x) != 0)
        {
            continue;
        }

        y = f(x);
        if (fabs(y) > 1e4)
        {
            continue;
        }

        if (valid_count == 0)
        {
            min_y = y;
            max_y = y;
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
        valid_count++;
    }

    if (valid_count == 0)
    {
        return 0;
    }

    if (fabs(max_y - min_y) < ZERO_TOL)
    {
        min_y -= 1.0;
        max_y += 1.0;
    }

    *out_min_y = min_y;
    *out_max_y = max_y;

    if (min_y <= 0.0 && max_y >= 0.0)
    {
        *out_zero_col = (int)((0.0 - min_y) / (max_y - min_y) * (SCREEN_COLS - 1) + 0.5);
    }
    else
    {
        *out_zero_col = -1;
    }

    return valid_count;
}

int calc_val_column(double y, double min_y, double max_y)
{
    return (int)((y - min_y) / (max_y - min_y) * (SCREEN_COLS - 1) + 0.5);
}

double calc_step_point(double x_min, double dx, int idx)
{
    return x_min + idx * dx;
}

double calc_random_point(double x_min, double x_max)
{
    double ratio = ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
    return x_min + ratio * (x_max - x_min);
}


int calc_max_on_grid(double (*f)(double), int (*validate)(double), double xn, double h, int start_idx, int end_idx, double* out_max_x, double* out_max_y)
{
    int i;
    int has_valid = 0;
    double best_x = 0.0;
    double best_y = 0.0;

    for (i = start_idx; i <= end_idx; i++)
    {
        double x = xn + i * h;
        double y;

        if (validate(x) != 0)
        {
            continue;
        }

        y = f(x);
        if (!isfinite(y))
        {
            continue;
        }

        if (!has_valid || y > best_y)
        {
            best_y = y;
            best_x = x;
            has_valid = 1;
        }
    }

    if (!has_valid)
    {
        return 0;
    }

    *out_max_x = best_x;
    *out_max_y = best_y;
    return 1;
}

int find_arg_by_value(double (*f)(double), int (*validate)(double), double xn, double h, int start_idx, int end_idx, double target_y, double eps, double* out_found_x, double* out_found_y)
{
    int i;

    for (i = start_idx; i <= end_idx; i++)
    {
        double x = xn + i * h;
        double y;

        if (validate(x) != 0)
        {
            continue;
        }

        y = f(x);
        if (fabs(y - target_y) <= eps)
        {
            *out_found_x = x;
            *out_found_y = y;
            return 1;
        }
    }

    return 0;
}

int compress_consecutive(double* arr, int n)
{
    int write_idx = 1;
    int read_idx;

    if (n <= 1)
    {
        return n;
    }

    for (read_idx = 1; read_idx < n; read_idx++)
    {
        if (*(arr + read_idx) != *(arr + write_idx - 1))
        {
            *(arr + write_idx) = *(arr + read_idx);
            write_idx++;
        }
    }

    return write_idx;
}
