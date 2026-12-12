/*
 * Автор: Студент группы бИД-261 Орлова Эльвира
 * Программа анализа функций Y(x), V(x) и обработки одномерного массива
 */

#define _CRT_SECURE_NO_DEPRECATE
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define PLOT_W 60
#define PLOT_H 40
#define MAX_ARR_SIZE 100
#define MAX_FILENAME 128
#define TEN_POINTS 10
#define EPS_DIVISOR 10000.0
#define DOMAIN_EPS 1e-12
#define EXP_MIN_X -350.0
#define RAND_MARGIN 1e-6
#define RAND_MIN_VAL 1
#define RAND_MAX_VAL 5

typedef double (*TFun)(double);

double calc_y(double x);
double calc_v(double x);
int is_in_domain(int selected_fn, double x);
int parse_bounds(char left_br, char right_br);
int print_one_row(TFun pfn, int selected_fn, double x, char fn_name);
int print_tab_interval(TFun pfn, int selected_fn, double start_x, double end_x, double step_h, int bound_mode, char fn_name);
int plot_graph(double x_left, double x_right, TFun pfn, int selected_fn, char fn_name);
int run_custom_list(TFun pfn, int selected_fn, char fn_name);
int run_ten_steps(TFun pfn, int selected_fn, char fn_name);
int run_random_points(TFun pfn, int selected_fn, char fn_name);
int file_read_args(TFun pfn, int selected_fn, char fn_name);
int file_save_table(TFun pfn, int selected_fn, char fn_name);
int find_max_on_interval(TFun pfn, int selected_fn, char fn_name);
int find_arg_by_value(TFun pfn, int selected_fn, char fn_name);
int delete_repeats(int arr[], int size);
int run_individual_task();

int main()
{
	int selected_fn;                /* выбор функции или раздела в главном меню */
	int menu;                       /* выбор действия в подменю функции */
	int bound_mode;                 /* тип интервала по скобкам (1..4) */
	int mode_choice;                /* выбор специального режима расчета */
	int opt_choice;                 /* выбор дополнительной опции */
	double input_x;                 /* аргумент x для вычисления в точке */
	double start_x;                 /* левая граница интервала */
	double end_x;                   /* правая граница интервала */
	double step_h;                  /* шаг табуляции */
	double fn_val;                  /* вычисленное значение функции */
	char left_br;                   /* символ левой скобки интервала */
	char right_br;                  /* символ правой скобки интервала */
	char fn_name;                   /* буквенное обозначение функции ('Y' или 'V') */
	TFun pactive_fn = 0;            /* указатель на текущую выбранную функцию */

	setlocale(LC_CTYPE, "ru_RU.UTF-8");
	srand((unsigned int)time((time_t*)0));

	puts("==================================================================");
	puts("Программа анализа математических функций Y(x), V(x)");
	puts("и обработки целочисленного массива (удаление подряд идущих повторов).");
	puts("==================================================================");

	while (1) {
		puts("\n******************* ФУНКЦИИ *******************");
		puts("           cos(sin(5*PI*x))            ");
		puts("Y(x) = ---------------------- - cos(PI*x)");
		puts("                 x                      ");
		puts("         _                              ");
		puts("        |   |x|                         ");
		puts("        |  ------ * e^-2x     , если x < 0      ");
		puts("        |  1 + x^2                      ");
		puts("V(x) = <   (1 + x^2)^1/2      , если 0 <= x < 1 ");
		puts("        |  1 + sin(x)                   ");
		puts("        |_ ---------- + 3*x   , если x >= 1     ");
		puts("             1 + x                      ");
		puts("\n**************** ВЫБОР ФУНКЦИИ ****************");
		puts("1. Функция Y(x)");
		puts("2. Функция V(x)");
		puts("3. Индивидуальное задание (обработка массива)");
		puts("0. Завершение работы");
		printf("Ваш выбор: ");

		if (scanf("%d", &selected_fn) != 1) {
			puts("\nОшибка: необходимо ввести число!");
			break;
		}
		if (selected_fn == 0) {
			break;
		}
		if (selected_fn == 3) {
			run_individual_task();
			continue;
		}
		if (selected_fn != 1 && selected_fn != 2) {
			puts("\nОшибка: неверный выбор функции! Попробуйте снова.");
			continue;
		}

		pactive_fn = (selected_fn == 1) ? calc_y : calc_v;
		fn_name = (selected_fn == 1) ? 'Y' : 'V';

		puts("\n************* ВЫБОР ДЕЙСТВИЯ *************");
		printf("1. Найти значение функции %c(x) в точке x\n", fn_name);
		printf("2. Табулировать функцию %c(x)\n", fn_name);
		printf("3. Построить график функции %c(x)\n", fn_name);
		puts("4. Специальные режимы расчета");
		puts("5. Дополнительные опции (файлы, поиск и ИДЗ)");
		puts("0. Вернуться к выбору функции");
		printf("Ваш выбор: ");

		if (scanf("%d", &menu) != 1) {
			puts("\nОшибка: необходимо ввести число!");
			break;
		}
		if (menu == 0) {
			continue;
		}

		switch (menu) {
		case 1:
			/* Вычисление значения функции в одной заданной точке */
			printf("\nВведите значение аргумента x: ");
			if (scanf("%lf", &input_x) != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}
			if (!is_in_domain(selected_fn, input_x)) {
				printf("\nОшибка: значение x = %.4lf вне ОДЗ!\n", input_x);
			}
			else {
				fn_val = pactive_fn(input_x);
				printf("\nРезультат: %c(%.4lf) = %.6lf\n", fn_name, input_x, fn_val);
			}
			break;

		case 2:
			/* Табулирование функции на интервале с заданными скобками и шагом */
			printf("\nВведите границы (например: [ 1 , 5 )): ");
			if (scanf(" %c %lf , %lf %c", &left_br, &start_x, &end_x, &right_br) != 4) {
				puts("\nОшибка: неверный формат ввода границ! Используйте вид (xn, xk).");
				break;
			}
			bound_mode = parse_bounds(left_br, right_br);
			if (bound_mode == -1) {
				puts("\nОшибка: недопустимые скобки! Разрешены только '( )', '[ ]'.");
				break;
			}
			if (bound_mode == 1) {
				printf("\nОтрезок [%.2lf, %.2lf]", start_x, end_x);
			}
			else if (bound_mode == 2) {
				printf("\nИнтервал (%.2lf, %.2lf)", start_x, end_x);
			}
			else if (bound_mode == 3) {
				printf("\nПолуинтервал [%.2lf, %.2lf)", start_x, end_x);
			}
			else if (bound_mode == 4) {
				printf("\nПолуинтервал (%.2lf, %.2lf]", start_x, end_x);
			}

			printf("\nВведите шаг табуляции (h): ");
			if (scanf("%lf", &step_h) != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}
			if (step_h <= 0.0) {
				puts("\nОшибка: шаг должен быть больше 0!");
				break;
			}
			if (start_x >= end_x) {
				puts("\nОшибка: начало должно быть меньше конца!");
				break;
			}

			print_tab_interval(pactive_fn, selected_fn, start_x, end_x, step_h, bound_mode, fn_name);
			break;

		case 3:
			/* Построение текстового графика функции на отрезке */
			printf("\nВведите границы графика (x0 x1): ");
			if (scanf("%lf %lf", &start_x, &end_x) != 2) {
				puts("\nОшибка: необходимо ввести 2 числа!");
				break;
			}
			if (start_x >= end_x) {
				puts("\nОшибка: левая граница должна быть меньше правой!");
				break;
			}

			plot_graph(start_x, end_x, pactive_fn, selected_fn, fn_name);
			break;

		case 4:
			/* Специальные режимы расчета значений функции */
			puts("\n---------------- РЕЖИМ РАСЧЕТА ----------------");
			puts("1. Для заданного пользователем набора значений x");
			puts("2. От xmin с шагом dx для фиксированного количества (n = 10)");
			puts("3. Для N случайных значений в интервале (xmin, xmax)");
			printf("Ваш выбор: ");

			if (scanf("%d", &mode_choice) != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}

			if (mode_choice == 1) {
				run_custom_list(pactive_fn, selected_fn, fn_name);
			}
			else if (mode_choice == 2) {
				run_ten_steps(pactive_fn, selected_fn, fn_name);
			}
			else if (mode_choice == 3) {
				run_random_points(pactive_fn, selected_fn, fn_name);
			}
			else {
				puts("Ошибка: неверный режим расчета!");
			}
			break;

		case 5:
			/* Дополнительные опции: работа с файлами, поиск и индивидуальное задание */
			puts("\n------------ ДОПОЛНИТЕЛЬНЫЕ ОПЦИИ ------------");
			puts("1. Считывание значений аргумента x из файла");
			puts("2. Вывод таблицы значений функции в файл");
			puts("3. Определение максимального значения функции на интервале");
			puts("4. Линейный поиск аргумента x по заданному значению функции");
			puts("5. Индивидуальное задание (удаление подряд идущих дубликатов)");
			printf("Ваш выбор: ");

			if (scanf("%d", &opt_choice) != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}

			if (opt_choice == 1) {
				file_read_args(pactive_fn, selected_fn, fn_name);
			}
			else if (opt_choice == 2) {
				file_save_table(pactive_fn, selected_fn, fn_name);
			}
			else if (opt_choice == 3) {
				find_max_on_interval(pactive_fn, selected_fn, fn_name);
			}
			else if (opt_choice == 4) {
				find_arg_by_value(pactive_fn, selected_fn, fn_name);
			}
			else if (opt_choice == 5) {
				run_individual_task();
			}
			else {
				puts("Ошибка: неверный пункт дополнительных опций!");
			}
			break;

		default:
			/* Обработка неверного номера пункта меню */
			puts("Ошибка: неизвестная команда меню!");
			break;
		}
	}

	puts("\nПрограмма завершена.");
	return 0;
}

/*
 * Вычисляет значение первой функции Y(x)
 * x - значение аргумента
 * возвращает вычисленное значение Y(x)
 */
double calc_y(double x)
{
	return cos(sin(5.0 * M_PI * x)) / x - cos(M_PI * x);
}

/*
 * Вычисляет значение второй кусочно-заданной функции V(x)
 * x - значение аргумента
 * возвращает вычисленное значение V(x)
 */
double calc_v(double x)
{
	if (x < 0.0) {
		return (fabs(x) / (1.0 + x * x)) * exp(-2.0 * x);
	}
	else if (x >= 0.0 && x < 1.0) {
		return sqrt(1.0 + x * x);
	}
	else {
		return (1.0 + sin(x)) / (1.0 + x) + 3.0 * x;
	}
}

/*
 * Проверяет принадлежность аргумента x области допустимых значений
 * selected_fn - номер функции (1 - Y(x), 2 - V(x))
 * x - проверяемое значение аргумента
 * возвращает 1, если точка в ОДЗ, и 0 - в противном случае
 */
int is_in_domain(int selected_fn, double x)
{
	if (selected_fn == 1) {
		return fabs(x) >= DOMAIN_EPS;
	}
	return x >= EXP_MIN_X;
}

/*
 * Определяет тип числового промежутка по символам левой и правой скобок
 * left_br - символ левой скобки ('[' или '(')
 * right_br - символ правой скобки (']' или ')')
 * возвращает код типа (1..4) или -1 при недопустимых скобках
 */
int parse_bounds(char left_br, char right_br)
{
	if (left_br == '[' && right_br == ']') {
		return 1;
	}
	if (left_br == '(' && right_br == ')') {
		return 2;
	}
	if (left_br == '[' && right_br == ')') {
		return 3;
	}
	if (left_br == '(' && right_br == ']') {
		return 4;
	}
	return -1;
}

/*
 * Выводит одну строку с аргументом x и значением функции (или сообщением вне ОДЗ)
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции (1 или 2)
 * x - значение аргумента
 * fn_name - символ имени функции ('Y' или 'V')
 * возвращает 1 при успешном вычислении и 0, если точка вне ОДЗ
 */
int print_one_row(TFun pfn, int selected_fn, double x, char fn_name)
{
	if (!is_in_domain(selected_fn, x)) {
		printf("x = %10.4lf   ->     вне ОДЗ\n", x);
		return 0;
	}
	printf("x = %10.4lf   ->     %c(x) = %12.6lf\n", x, fn_name, pfn(x));
	return 1;
}

/*
 * Табулирует функцию на заданном промежутке и выводит таблицу в консоль
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * start_x - начальная граница
 * end_x - конечная граница
 * step_h - шаг изменения аргумента
 * bound_mode - код типа границ (1..4)
 * fn_name - символ имени функции
 * возвращает количество выведенных строк таблицы
 */
int print_tab_interval(TFun pfn, int selected_fn, double start_x, double end_x, double step_h, int bound_mode, char fn_name)
{
	int count = 0;                  /* счетчик выведенных точек */
	double eps;                     /* поправка для учета погрешности double */
	double cur_x;                   /* текущее значение аргумента */
	double limit_x;                 /* верхний предел цикла с учетом скобки */

	eps = step_h / EPS_DIVISOR;
	cur_x = (bound_mode == 2 || bound_mode == 4) ? (start_x + step_h) : start_x;
	limit_x = (bound_mode == 1 || bound_mode == 4) ? (end_x + eps) : (end_x - eps);

	printf("\n        x        |       %c(x)\n", fn_name);
	puts("--------------------------------------");

	while (cur_x <= limit_x) {
		if (!is_in_domain(selected_fn, cur_x)) {
			printf(" %15.4lf |     вне ОДЗ\n", cur_x);
		}
		else {
			printf(" %15.4lf | %15.6lf\n", cur_x, pfn(cur_x));
		}
		cur_x += step_h;
		count++;
	}
	return count;
}

/*
 * Строит псевдографический график функции в консоли
 * x_left - левая граница графика по оси X
 * x_right - правая граница графика по оси X
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает 1 при успешном построении и 0, если на отрезке нет точек в ОДЗ
 */
int plot_graph(double x_left, double x_right, TFun pfn, int selected_fn, char fn_name)
{
	char canvas[PLOT_W][PLOT_H];    /* двумерный массив символов экрана */
	double vals_y[PLOT_W];          /* массив значений функции по столбцам */
	int valid_pt[PLOT_W];           /* массив флагов принадлежности ОДЗ */
	double cur_x;                   /* текущий аргумент при обходе столбцов */
	double ymin = 0.0;              /* минимальное значение функции на отрезке */
	double ymax = 0.0;              /* максимальное значение функции на отрезке */
	double step_x;                  /* цена деления одного столбца по оси X */
	double step_y;                  /* цена деления одной строки по оси Y */
	int col;                        /* индекс столбца */
	int row;                        /* индекс строки */
	int zero_col;                   /* номер столбца оси Y (x = 0) */
	int zero_row;                   /* номер строки оси X (y = 0) */
	int has_valid = 0;              /* флаг наличия хотя бы одной точки в ОДЗ */

	step_x = (x_right - x_left) / (PLOT_W - 1);

	for (col = 0; col < PLOT_W; ++col) {
		cur_x = x_left + col * step_x;
		if (is_in_domain(selected_fn, cur_x)) {
			vals_y[col] = pfn(cur_x);
			valid_pt[col] = 1;
			if (!has_valid) {
				ymin = vals_y[col];
				ymax = vals_y[col];
				has_valid = 1;
			}
			if (vals_y[col] < ymin) {
				ymin = vals_y[col];
			}
			if (vals_y[col] > ymax) {
				ymax = vals_y[col];
			}
		}
		else {
			vals_y[col] = 0.0;
			valid_pt[col] = 0;
		}
	}

	if (!has_valid) {
		puts("\nОшибка: невозможно построить график, на интервале нет точек в ОДЗ.");
		return 0;
	}

	if (fabs(ymax - ymin) < DOMAIN_EPS) {
		ymax += 1.0;
		ymin -= 1.0;
	}

	step_y = (ymax - ymin) / (PLOT_H - 1);
	zero_row = (int)floor(ymax / step_y + 0.5);
	zero_col = (int)floor((0.0 - x_left) / step_x + 0.5);

	for (row = 0; row < PLOT_H; ++row) {
		for (col = 0; col < PLOT_W; ++col) {
			if (row == zero_row && col == zero_col) {
				canvas[col][row] = '+';
			}
			else if (row == zero_row) {
				canvas[col][row] = '-';
			}
			else if (col == zero_col) {
				canvas[col][row] = '|';
			}
			else {
				canvas[col][row] = ' ';
			}
		}
	}

	if (zero_row >= 0 && zero_row < PLOT_H) {
		canvas[PLOT_W - 1][zero_row] = '>';
	}
	if (zero_col >= 0 && zero_col < PLOT_W) {
		canvas[zero_col][0] = '^';
	}

	for (col = 0; col < PLOT_W; ++col) {
		if (valid_pt[col]) {
			row = (int)floor((ymax - vals_y[col]) / step_y + 0.5);
			if (row >= 0 && row < PLOT_H) {
				canvas[col][row] = '*';
			}
		}
	}

	printf("\nГрафик функции %c(x) на [%.2lf; %.2lf]:\n", fn_name, x_left, x_right);
	printf("Масштаб по Y: от %.4lf (низ) до %.4lf (верх)\n", ymin, ymax);
	puts("Оси: ось X вправо (->), ось Y вверх (^)\n");

	for (row = 0; row < PLOT_H; ++row) {
		for (col = 0; col < PLOT_W; ++col) {
			putchar(canvas[col][row]);
		}
		putchar('\n');
	}

	return 1;
}

/*
 * Вычисляет функцию для заданного пользователем набора значений аргумента x
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает 1 при успешном вводе всех элементов и 0 при ошибке ввода
 */
int run_custom_list(TFun pfn, int selected_fn, char fn_name)
{
	int count_n;                    /* количество вводимых аргументов */
	int i;                          /* счетчик цикла */
	double cur_x;                   /* очередное введенное значение x */

	printf("\nСколько значений x вы хотите ввести? ");
	if (scanf("%d", &count_n) != 1 || count_n <= 0) {
		puts("Ошибка: некорректное количество!");
		return 0;
	}

	for (i = 0; i < count_n; i++) {
		printf("x[%d] = ", i + 1);
		if (scanf("%lf", &cur_x) != 1) {
			puts("\nОшибка: необходимо ввести число! Ввод прерван.");
			return 0;
		}
		print_one_row(pfn, selected_fn, cur_x, fn_name);
	}

	return 1;
}

/*
 * Вычисляет 10 значений функции начиная от xmin с заданным шагом dx
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает 1 при успешном расчете и 0 при неверном вводе
 */
int run_ten_steps(TFun pfn, int selected_fn, char fn_name)
{
	int i;                          /* счетчик цикла */
	double x_min;                   /* начальное значение аргумента */
	double step_dx;                 /* шаг приращения аргумента */
	double cur_x;                   /* текущий аргумент */

	printf("\nВведите xmin и шаг dx: ");
	if (scanf("%lf %lf", &x_min, &step_dx) != 2) {
		puts("\nОшибка: необходимо ввести 2 числа!");
		return 0;
	}
	if (step_dx <= 0.0) {
		puts("\nОшибка: шаг dx должен быть больше 0!");
		return 0;
	}

	puts("\nРезультаты (10 точек):");
	for (i = 0; i < TEN_POINTS; i++) {
		cur_x = x_min + i * step_dx;
		print_one_row(pfn, selected_fn, cur_x, fn_name);
	}

	return 1;
}

/*
 * Вычисляет функцию для N случайных точек внутри открытого интервала (xmin, xmax)
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает 1 при успешном расчете и 0 при ошибке параметров
 */
int run_random_points(TFun pfn, int selected_fn, char fn_name)
{
	int count_n;                    /* количество случайных точек */
	int i;                          /* счетчик цикла */
	double x_min;                   /* левая граница интервала */
	double x_max;                   /* правая граница интервала */
	double ratio;                   /* нормированное случайное число [0..1] */
	double cur_x;                   /* случайный аргумент внутри интервала */

	printf("\nВведите границы интервала (xmin xmax) и количество точек N: ");
	if (scanf("%lf %lf %d", &x_min, &x_max, &count_n) != 3) {
		puts("\nОшибка: необходимо ввести 3 числа!");
		return 0;
	}
	if (x_min >= x_max || count_n <= 0) {
		puts("\nОшибка: неверный ввод параметров!");
		return 0;
	}

	puts("\nРезультаты (случайные точки):");
	for (i = 0; i < count_n; i++) {
		ratio = (double)rand() / RAND_MAX;
		if (ratio == 0.0) {
			ratio = RAND_MARGIN;
		}
		if (ratio == 1.0) {
			ratio = 1.0 - RAND_MARGIN;
		}
		cur_x = x_min + ratio * (x_max - x_min);
		print_one_row(pfn, selected_fn, cur_x, fn_name);
	}

	return 1;
}

/*
 * Считывает значения аргумента x из текстового файла и выводит результаты
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает количество прочитанных из файла чисел
 */
int file_read_args(TFun pfn, int selected_fn, char fn_name)
{
	char file_name[MAX_FILENAME];   /* имя входного файла */
	double cur_x;                   /* считанный из файла аргумент */
	int read_count = 0;             /* количество прочитанных чисел */
	FILE* pfp;                      /* файловый указатель */

	printf("\nВведите имя файла с аргументами (например, input.txt): ");
	if (scanf("%127s", file_name) != 1) {
		puts("Ошибка: неверное имя файла!");
		return 0;
	}

	pfp = fopen(file_name, "r");
	if (!pfp) {
		printf("Ошибка: не удалось открыть файл '%s'!\n", file_name);
		return 0;
	}

	printf("\nРезультаты из файла '%s':\n", file_name);
	while (fscanf(pfp, "%lf", &cur_x) == 1) {
		print_one_row(pfn, selected_fn, cur_x, fn_name);
		read_count++;
	}

	fclose(pfp);

	if (read_count == 0) {
		puts("Предупреждение: в файле не найдено ни одного числа.");
		return 0;
	}

	return read_count;
}

/*
 * Сохраняет таблицу значений функции на отрезке в текстовый файл
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает количество записанных в файл строк
 */
int file_save_table(TFun pfn, int selected_fn, char fn_name)
{
	char file_name[MAX_FILENAME];   /* имя выходного файла */
	double start_x;                 /* левая граница отрезка */
	double end_x;                   /* правая граница отрезка */
	double step_h;                  /* шаг табуляции */
	double eps;                     /* допуск погрешности double */
	double cur_x;                   /* текущий аргумент */
	int written_count = 0;          /* количество записанных строк */
	FILE* pfp;                      /* файловый указатель */

	printf("\nВведите имя файла для сохранения (например, output.txt): ");
	if (scanf("%127s", file_name) != 1) {
		puts("Ошибка: неверное имя файла!");
		return 0;
	}

	printf("Введите границы отрезка [xn xk] и шаг h: ");
	if (scanf("%lf %lf %lf", &start_x, &end_x, &step_h) != 3) {
		puts("Ошибка: необходимо ввести 3 числа!");
		return 0;
	}
	if (start_x >= end_x || step_h <= 0.0) {
		puts("Ошибка: неверные границы или шаг!");
		return 0;
	}

	pfp = fopen(file_name, "w");
	if (!pfp) {
		printf("Ошибка: не удалось создать файл '%s'!\n", file_name);
		return 0;
	}

	eps = step_h / EPS_DIVISOR;
	cur_x = start_x;

	fprintf(pfp, "        x        |       %c(x)\n", fn_name);
	fprintf(pfp, "--------------------------------------\n");

	while (cur_x <= end_x + eps) {
		if (!is_in_domain(selected_fn, cur_x)) {
			fprintf(pfp, " %15.4lf |     вне ОДЗ\n", cur_x);
		}
		else {
			fprintf(pfp, " %15.4lf | %15.6lf\n", cur_x, pfn(cur_x));
		}
		cur_x += step_h;
		written_count++;
	}

	fclose(pfp);
	printf("Таблица успешно сохранена в файл '%s' (строк: %d).\n", file_name, written_count);
	return written_count;
}

/*
 * Находит максимальное значение функции на заданном отрезке с шагом h
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает 1 при успешном поиске и 0, если на отрезке нет точек в ОДЗ
 */
int find_max_on_interval(TFun pfn, int selected_fn, char fn_name)
{
	double start_x;                 /* левая граница отрезка */
	double end_x;                   /* правая граница отрезка */
	double step_h;                  /* шаг перебора */
	double eps;                     /* допуск погрешности double */
	double cur_x;                   /* текущий аргумент */
	double cur_y;                   /* текущее значение функции */
	double max_y = 0.0;             /* найденное максимальное значение */
	double max_x = 0.0;             /* аргумент, при котором достигнут максимум */
	int has_valid = 0;              /* флаг наличия допустимых точек */

	printf("\nВведите границы отрезка [xn xk] и шаг h для поиска максимума: ");
	if (scanf("%lf %lf %lf", &start_x, &end_x, &step_h) != 3) {
		puts("Ошибка: необходимо ввести 3 числа!");
		return 0;
	}
	if (start_x >= end_x || step_h <= 0.0) {
		puts("Ошибка: неверные границы или шаг!");
		return 0;
	}

	eps = step_h / EPS_DIVISOR;
	cur_x = start_x;

	while (cur_x <= end_x + eps) {
		if (is_in_domain(selected_fn, cur_x)) {
			cur_y = pfn(cur_x);
			if (!has_valid || cur_y > max_y) {
				max_y = cur_y;
				max_x = cur_x;
				has_valid = 1;
			}
		}
		cur_x += step_h;
	}

	if (!has_valid) {
		puts("Ошибка: на заданном отрезке нет точек в ОДЗ!");
		return 0;
	}

	printf("Максимальное значение: %c(%.4lf) = %.6lf\n", fn_name, max_x, max_y);
	return 1;
}

/*
 * Выполняет линейный поиск аргумента x по заданному значению функции с точностью
 * pfn - указатель на вычисляемую функцию
 * selected_fn - номер выбранной функции
 * fn_name - символ имени функции
 * возвращает количество найденных значений аргумента x
 */
int find_arg_by_value(TFun pfn, int selected_fn, char fn_name)
{
	double start_x;                 /* левая граница поиска */
	double end_x;                   /* правая граница поиска */
	double step_h;                  /* шаг поиска */
	double target_y;                /* искомое значение функции */
	double tol_eps;                 /* заданная пользователем точность */
	double eps;                     /* допуск погрешности double */
	double cur_x;                   /* текущий аргумент */
	double cur_y;                   /* текущее значение функции */
	int found_count = 0;            /* счетчик найденных совпадений */

	printf("\nВведите границы отрезка [xn xk] и шаг поиска h: ");
	if (scanf("%lf %lf %lf", &start_x, &end_x, &step_h) != 3) {
		puts("Ошибка: необходимо ввести 3 числа!");
		return 0;
	}
	if (start_x >= end_x || step_h <= 0.0) {
		puts("Ошибка: неверные границы или шаг!");
		return 0;
	}

	printf("Введите искомое значение функции Y0 и точность eps (например, 2.0 0.01): ");
	if (scanf("%lf %lf", &target_y, &tol_eps) != 2 || tol_eps <= 0.0) {
		puts("Ошибка: некорректное значение или точность!");
		return 0;
	}

	eps = step_h / EPS_DIVISOR;
	cur_x = start_x;

	printf("\nРезультаты линейного поиска (%c(x) ≈ %.4lf с точностью %.4lf):\n", fn_name, target_y, tol_eps);
	while (cur_x <= end_x + eps) {
		if (is_in_domain(selected_fn, cur_x)) {
			cur_y = pfn(cur_x);
			if (fabs(cur_y - target_y) <= tol_eps) {
				printf("Найдено: x = %10.4lf  (%c(x) = %12.6lf)\n", cur_x, fn_name, cur_y);
				found_count++;
			}
		}
		cur_x += step_h;
	}

	if (found_count == 0) {
		puts("Значения функции с заданной точностью на отрезке не найдены.");
	}

	return found_count;
}

/*
 * Удаляет из массива одинаковые подряд идущие элементы, оставляя их по одному
 * arr - обрабатываемый целочисленный массив
 * size - исходное количество элементов в массиве
 * возвращает новый размер массива после удаления повторов
 */
int delete_repeats(int arr[], int size)
{
	int new_size = 1;               /* индекс записи и новая длина массива */
	int i;                          /* счетчик прохода по исходному массиву */

	if (size <= 0) {
		return 0;
	}

	for (i = 1; i < size; i++) {
		if (arr[i] != arr[new_size - 1]) {
			arr[new_size] = arr[i];
			new_size++;
		}
	}
	return new_size;
}

/*
 * Выполняет сценарий индивидуального задания по обработке одномерного массива
 * возвращает новый размер обработанного массива или 0 при ошибке ввода
 */
int run_individual_task()
{
	int arr[MAX_ARR_SIZE];          /* статический массив целых чисел */
	int size;                       /* исходный размер массива */
	int updated_size;               /* размер массива после сжатия */
	int fill_choice;                /* выбор способа заполнения массива */
	int i;                          /* счетчик цикла */

	puts("\n-------- ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ --------");
	puts("Удаление одинаковых подряд идущих элементов массива");
	printf("Введите размер массива (от 1 до %d): ", MAX_ARR_SIZE);

	if (scanf("%d", &size) != 1 || size < 1 || size > MAX_ARR_SIZE) {
		puts("Ошибка: некорректный размер массива!");
		return 0;
	}

	puts("1. Ввод элементов с клавиатуры");
	puts("2. Заполнение случайными числами (от 1 до 5)");
	printf("Ваш выбор: ");

	if (scanf("%d", &fill_choice) != 1) {
		puts("Ошибка: необходимо ввести число!");
		return 0;
	}

	if (fill_choice == 1) {
		printf("Введите %d целых чисел:\n", size);
		for (i = 0; i < size; i++) {
			printf("A[%d] = ", i);
			if (scanf("%d", &arr[i]) != 1) {
				puts("Ошибка: необходимо ввести целое число!");
				return 0;
			}
		}
	}
	else if (fill_choice == 2) {
		for (i = 0; i < size; i++) {
			arr[i] = RAND_MIN_VAL + rand() % (RAND_MAX_VAL - RAND_MIN_VAL + 1);
		}
	}
	else {
		puts("Ошибка: неверный способ заполнения!");
		return 0;
	}

	printf("\nИсходный массив (размер %d):\n", size);
	for (i = 0; i < size; i++) {
		printf("A[%d] = %d  ", i, arr[i]);
	}
	puts("");

	updated_size = delete_repeats(arr, size);

	printf("\nМассив после удаления подряд идущих дубликатов (новый размер %d):\n", updated_size);
	for (i = 0; i < updated_size; i++) {
		printf("A[%d] = %d  ", i, arr[i]);
	}
	puts("");

	return updated_size;
}
