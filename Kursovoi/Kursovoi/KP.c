/*
 * Автор: Студент группы бИД-261 Орлова Эльвира
 * Программа анализа функций Y(x), V(x) и обработки одномерного массива
 */

#define _CRT_SECURE_NO_DEPRECATE
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <locale.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define PLOT_W 60
#define PLOT_H 40
#define MAX_FILENAME 128
#define TEN_POINTS 10
#define DOMAIN_EPS 1e-12
#define RAND_MARGIN 1e-6
#define RAND_MIN_VAL 1
#define RAND_MAX_VAL 5

typedef double (*TFun)(double);

double calc_y(double x);
double calc_v(double x);
int is_in_domain(TFun pfn, double x);
int parse_bounds(char left_br, char right_br);
int calc_tab_interval(TFun pfn, double start_x, double end_x, double step_h, int bound_mode, double* px, double* py, int* pvalid);
int fill_plot_canvas(double x_left, double x_right, TFun pfn, char canvas[PLOT_W][PLOT_H], double* pymin, double* pymax);
int fill_ten_steps(TFun pfn, double x_min, double step_dx, double* px, double* py, int* pvalid);
int fill_random_points(TFun pfn, double x_min, double x_max, int count_n, double* px, double* py, int* pvalid);
int read_args_from_file(const char* pfile_name, double* px, int max_count);
int write_table_to_file(const char* pfile_name, TFun pfn, double start_x, double end_x, double step_h, char fn_name);
int find_max_interval(TFun pfn, double start_x, double end_x, double step_h, double* pmax_x, double* pmax_y);
int find_arg_linear(TFun pfn, double start_x, double end_x, double step_h, double target_y, double tol_eps, double* pfound_x, double* pfound_y, int max_count);
int delete_repeats(int* parr, int size);

int main()
{
	int selected_fn;                /* выбор функции или раздела в главном меню */
	int menu;                       /* выбор действия в подменю функции */
	int bound_mode;                 /* тип интервала по скобкам (1..4) */
	int mode_choice;                /* выбор специального режима расчета */
	int opt_choice;                 /* выбор дополнительной опции */
	int fill_choice;                /* способ заполнения массива в ИДЗ */
	int scan_res;                   /* результат выполнения scanf */
	int count;                      /* количество вычисленных или найденных точек */
	int size;                       /* исходный размер динамического массива */
	int updated_size;               /* размер массива после удаления повторов */
	int capacity;                   /* расчетная емкость динамического массива */
	int found_max;                  /* флаг успешного нахождения максимума */
	int plot_ok;                    /* флаг успешного построения графика */
	int input_ok;                   /* флаг корректности ручного ввода массива */
	int i, j;
	double input_x;                 /* аргумент x для вычисления в точке */
	double start_x;                 /* левая граница интервала */
	double end_x;                   /* правая граница интервала */
	double step_h;                  /* шаг изменения аргумента */
	double target_y;                /* искомое значение функции при поиске */
	double tol_eps;                 /* точность линейного поиска */
	double ymin;                    /* минимум функции на графике */
	double ymax;                    /* максимум функции на графике */
	double max_x;                   /* аргумент точки максимума */
	double max_y;                   /* максимальное значение функции */
	double* px = 0;                 /* динамический массив аргументов */
	double* py = 0;                 /* динамический массив значений функции */
	int* pvalid = 0;                /* динамический массив флагов ОДЗ */
	int* parr = 0;                  /* динамический массив целых чисел для ИДЗ */
	char left_br;                   /* левая скобка интервала */
	char right_br;                  /* правая скобка интервала */
	char fn_name;                   /* буквенное имя функции ('Y' или 'V') */
	char file_name[MAX_FILENAME];   /* имя текстового файла */
	char canvas[PLOT_W][PLOT_H];    /* матрица символов для вывода графика */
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

		scan_res = scanf("%d", &selected_fn);
		if (scan_res != 1) {
			puts("\nОшибка: необходимо ввести число!");
			break;
		}
		if (selected_fn == 0) {
			break;
		}
		if (selected_fn == 3) {
			puts("\n-------- ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ --------");
			puts("Удаление одинаковых подряд идущих элементов массива");
			printf("Введите размер массива (целое число > 0): ");
			scan_res = scanf("%d", &size);
			if (scan_res != 1 || size <= 0) {
				puts("Ошибка: некорректный размер массива!");
				continue;
			}

			parr = (int*)malloc((size_t)size * sizeof(int));
			if (parr == 0) {
				puts("Ошибка: не удалось выделить память под массив!");
				continue;
			}

			puts("1. Ввод элементов с клавиатуры");
			puts("2. Заполнение случайными числами (от 1 до 5)");
			printf("Ваш выбор: ");
			scan_res = scanf("%d", &fill_choice);
			if (scan_res != 1) {
				puts("Ошибка: необходимо ввести число!");
				free(parr);
				parr = 0;
				continue;
			}

			input_ok = 1;
			if (fill_choice == 1) {
				printf("Введите %d целых чисел:\n", size);
				for (i = 0; i < size; i++) {
					printf("A[%d] = ", i);
					scan_res = scanf("%d", &parr[i]);
					if (scan_res != 1) {
						puts("Ошибка: необходимо ввести целое число!");
						input_ok = 0;
						break;
					}
				}
			}
			else if (fill_choice == 2) {
				for (i = 0; i < size; i++) {
					parr[i] = RAND_MIN_VAL + rand() % (RAND_MAX_VAL - RAND_MIN_VAL + 1);
				}
			}
			else {
				puts("Ошибка: неверный способ заполнения!");
				input_ok = 0;
			}

			if (input_ok) {
				printf("\nИсходный массив (размер %d):\n", size);
				for (i = 0; i < size; i++) {
					printf("A[%d] = %d  ", i, parr[i]);
				}
				puts("");

				updated_size = delete_repeats(parr, size);

				printf("\nМассив после удаления подряд идущих дубликатов (новый размер %d):\n", updated_size);
				for (i = 0; i < updated_size; i++) {
					printf("A[%d] = %d  ", i, parr[i]);
				}
				puts("");
			}

			free(parr);
			parr = 0;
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
		puts("5. Дополнительные опции (работа с файлами и поиск)");
		puts("0. Вернуться к выбору функции");
		printf("Ваш выбор: ");

		scan_res = scanf("%d", &menu);
		if (scan_res != 1) {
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
			scan_res = scanf("%lf", &input_x);
			if (scan_res != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}
			if (!is_in_domain(pactive_fn, input_x)) {
				printf("\nОшибка: значение x = %.4lf вне ОДЗ!\n", input_x);
			}
			else {
				printf("\nРезультат: %c(%.4lf) = %.6lf\n", fn_name, input_x, pactive_fn(input_x));
			}
			break;

		case 2:
			/* Табулирование функции на интервале с заданными скобками и шагом */
			printf("\nВведите границы (например: [ 1 , 5 )): ");
			scan_res = scanf(" %c %lf , %lf %c", &left_br, &start_x, &end_x, &right_br);
			if (scan_res != 4) {
				puts("\nОшибка: неверный формат ввода границ! Используйте вид (xn, xk).");
				break;
			}
			bound_mode = parse_bounds(left_br, right_br);
			if (bound_mode == -1) {
				puts("\nОшибка: недопустимые скобки! Разрешены только '( )', '[ ]'.");
				break;
			}

			printf("Введите шаг табуляции (h): ");
			scan_res = scanf("%lf", &step_h);
			if (scan_res != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}
			if (step_h <= 0.0 || start_x >= end_x) {
				puts("\nОшибка: шаг должен быть > 0, а начало < конца!");
				break;
			}

			capacity = (int)floor((end_x - start_x) / step_h) + 2;
			px = (double*)malloc((size_t)capacity * sizeof(double));
			py = (double*)malloc((size_t)capacity * sizeof(double));
			pvalid = (int*)malloc((size_t)capacity * sizeof(int));
			if (px == 0 || py == 0 || pvalid == 0) {
				puts("\nОшибка: недостаточно памяти!");
				free(px);
				free(py);
				free(pvalid);
				px = 0;
				py = 0;
				pvalid = 0;
				break;
			}

			count = calc_tab_interval(pactive_fn, start_x, end_x, step_h, bound_mode, px, py, pvalid);

			printf("\n        x        |       %c(x)\n", fn_name);
			puts("--------------------------------------");
			for (i = 0; i < count; i++) {
				if (!pvalid[i]) {
					printf(" %15.4lf |     вне ОДЗ\n", px[i]);
				}
				else {
					printf(" %15.4lf | %15.6lf\n", px[i], py[i]);
				}
			}

			free(px);
			free(py);
			free(pvalid);
			px = 0;
			py = 0;
			pvalid = 0;
			break;

		case 3:
			/* Построение текстового графика функции на отрезке */
			printf("\nВведите границы графика (x0 x1): ");
			scan_res = scanf("%lf %lf", &start_x, &end_x);
			if (scan_res != 2) {
				puts("\nОшибка: необходимо ввести 2 числа!");
				break;
			}
			if (start_x >= end_x) {
				puts("\nОшибка: левая граница должна быть меньше правой!");
				break;
			}

			plot_ok = fill_plot_canvas(start_x, end_x, pactive_fn, canvas, &ymin, &ymax);
			if (!plot_ok) {
				puts("\nОшибка: невозможно построить график, на интервале нет точек в ОДЗ.");
			}
			else {
				printf("\nГрафик функции %c(x) на [%.2lf; %.2lf]:\n", fn_name, start_x, end_x);
				printf("Масштаб по Y: от %.4lf (низ) до %.4lf (верх)\n", ymin, ymax);
				puts("Оси: ось X вправо (->), ось Y вверх (^)\n");
				for (j = 0; j < PLOT_H; j++) {
					for (i = 0; i < PLOT_W; i++) {
						putchar(canvas[i][j]);
					}
					putchar('\n');
				}
			}
			break;

		case 4:
			/* Специальные режимы расчета значений функции */
			puts("\n---------------- РЕЖИМ РАСЧЕТА ----------------");
			puts("1. Для заданного пользователем набора значений x");
			puts("2. От xmin с шагом dx для фиксированного количества (n = 10)");
			puts("3. Для N случайных значений в интервале (xmin, xmax)");
			printf("Ваш выбор: ");

			scan_res = scanf("%d", &mode_choice);
			if (scan_res != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}

			if (mode_choice == 1) {
				printf("\nСколько значений x вы хотите ввести? ");
				scan_res = scanf("%d", &count);
				if (scan_res != 1 || count <= 0) {
					puts("Ошибка: некорректное количество!");
					break;
				}
				px = (double*)malloc((size_t)count * sizeof(double));
				if (px == 0) {
					puts("Ошибка: недостаточно памяти!");
					break;
				}
				input_ok = 1;
				for (i = 0; i < count; i++) {
					printf("x[%d] = ", i + 1);
					scan_res = scanf("%lf", &px[i]);
					if (scan_res != 1) {
						puts("Ошибка: необходимо ввести число! Расчет отменен.");
						input_ok = 0;
						break;
					}
				}
				if (input_ok) {
					puts("\nРезультаты:");
					for (i = 0; i < count; i++) {
						if (!is_in_domain(pactive_fn, px[i])) {
							printf("x = %10.4lf   ->     вне ОДЗ\n", px[i]);
						}
						else {
							printf("x = %10.4lf   ->     %c(x) = %12.6lf\n", px[i], fn_name, pactive_fn(px[i]));
						}
					}
				}
				free(px);
				px = 0;
			}
			else if (mode_choice == 2) {
				printf("\nВведите xmin и шаг dx: ");
				scan_res = scanf("%lf %lf", &start_x, &step_h);
				if (scan_res != 2 || step_h <= 0.0) {
					puts("Ошибка: необходимо ввести корректные xmin и шаг dx > 0!");
					break;
				}
				px = (double*)malloc((size_t)TEN_POINTS * sizeof(double));
				py = (double*)malloc((size_t)TEN_POINTS * sizeof(double));
				pvalid = (int*)malloc((size_t)TEN_POINTS * sizeof(int));
				if (px == 0 || py == 0 || pvalid == 0) {
					puts("Ошибка: недостаточно памяти!");
					free(px);
					free(py);
					free(pvalid);
					px = 0;
					py = 0;
					pvalid = 0;
					break;
				}
				count = fill_ten_steps(pactive_fn, start_x, step_h, px, py, pvalid);
				puts("\nРезультаты (10 точек):");
				for (i = 0; i < count; i++) {
					if (!pvalid[i]) {
						printf("x = %10.4lf   ->     вне ОДЗ\n", px[i]);
					}
					else {
						printf("x = %10.4lf   ->     %c(x) = %12.6lf\n", px[i], fn_name, py[i]);
					}
				}
				free(px);
				free(py);
				free(pvalid);
				px = 0;
				py = 0;
				pvalid = 0;
			}
			else if (mode_choice == 3) {
				printf("\nВведите границы интервала (xmin xmax) и количество точек N: ");
				scan_res = scanf("%lf %lf %d", &start_x, &end_x, &count);
				if (scan_res != 3 || start_x >= end_x || count <= 0) {
					puts("Ошибка: неверный ввод параметров!");
					break;
				}
				px = (double*)malloc((size_t)count * sizeof(double));
				py = (double*)malloc((size_t)count * sizeof(double));
				pvalid = (int*)malloc((size_t)count * sizeof(int));
				if (px == 0 || py == 0 || pvalid == 0) {
					puts("Ошибка: недостаточно памяти!");
					free(px);
					free(py);
					free(pvalid);
					px = 0;
					py = 0;
					pvalid = 0;
					break;
				}
				fill_random_points(pactive_fn, start_x, end_x, count, px, py, pvalid);
				puts("\nРезультаты (случайные точки):");
				for (i = 0; i < count; i++) {
					if (!pvalid[i]) {
						printf("x = %10.4lf   ->     вне ОДЗ\n", px[i]);
					}
					else {
						printf("x = %10.4lf   ->     %c(x) = %12.6lf\n", px[i], fn_name, py[i]);
					}
				}
				free(px);
				free(py);
				free(pvalid);
				px = 0;
				py = 0;
				pvalid = 0;
			}
			else {
				puts("Ошибка: неверный режим расчета!");
			}
			break;

		case 5:
			/* Дополнительные опции: работа с файлами и поиск значений */
			puts("\n------------ ДОПОЛНИТЕЛЬНЫЕ ОПЦИИ ------------");
			puts("1. Считывание значений аргумента x из файла");
			puts("2. Вывод таблицы значений функции в файл");
			puts("3. Определение максимального значения функции на интервале");
			puts("4. Линейный поиск аргумента x по заданному значению функции");
			printf("Ваш выбор: ");

			scan_res = scanf("%d", &opt_choice);
			if (scan_res != 1) {
				puts("\nОшибка: необходимо ввести число!");
				break;
			}

			if (opt_choice == 1) {
				printf("\nВведите имя файла с аргументами (например, input.txt): ");
				scan_res = scanf("%127s", file_name);
				if (scan_res != 1) {
					puts("Ошибка: неверное имя файла!");
					break;
				}
				px = (double*)malloc((size_t)MAX_FILENAME * sizeof(double));
				if (px == 0) {
					puts("Ошибка: недостаточно памяти!");
					break;
				}
				count = read_args_from_file(file_name, px, MAX_FILENAME);
				if (count == -1) {
					printf("Ошибка: не удалось открыть файл '%s'!\n", file_name);
				}
				else if (count == 0) {
					puts("Предупреждение: в файле не найдено ни одного числа.");
				}
				else {
					printf("\nРезультаты из файла '%s':\n", file_name);
					for (i = 0; i < count; i++) {
						if (!is_in_domain(pactive_fn, px[i])) {
							printf("x = %10.4lf   ->     вне ОДЗ\n", px[i]);
						}
						else {
							printf("x = %10.4lf   ->     %c(x) = %12.6lf\n", px[i], fn_name, pactive_fn(px[i]));
						}
					}
				}
				free(px);
				px = 0;
			}
			else if (opt_choice == 2) {
				printf("\nВведите имя файла для сохранения (например, output.txt): ");
				scan_res = scanf("%127s", file_name);
				if (scan_res != 1) {
					puts("Ошибка: неверное имя файла!");
					break;
				}
				printf("Введите границы отрезка [xn xk] и шаг h: ");
				scan_res = scanf("%lf %lf %lf", &start_x, &end_x, &step_h);
				if (scan_res != 3 || start_x >= end_x || step_h <= 0.0) {
					puts("Ошибка: неверные границы или шаг!");
					break;
				}
				count = write_table_to_file(file_name, pactive_fn, start_x, end_x, step_h, fn_name);
				if (count == -1) {
					printf("Ошибка: не удалось создать файл '%s'!\n", file_name);
				}
				else {
					printf("Таблица сохранена в файл '%s' (строк: %d).\n", file_name, count);
				}
			}
			else if (opt_choice == 3) {
				printf("\nВведите границы отрезка [xn xk] и шаг h: ");
				scan_res = scanf("%lf %lf %lf", &start_x, &end_x, &step_h);
				if (scan_res != 3 || start_x >= end_x || step_h <= 0.0) {
					puts("Ошибка: неверные границы или шаг!");
					break;
				}
				found_max = find_max_interval(pactive_fn, start_x, end_x, step_h, &max_x, &max_y);
				if (!found_max) {
					puts("Ошибка: на заданном отрезке нет точек в ОДЗ!");
				}
				else {
					printf("Максимальное значение: %c(%.4lf) = %.6lf\n", fn_name, max_x, max_y);
				}
			}
			else if (opt_choice == 4) {
				printf("\nВведите границы отрезка [xn xk] и шаг поиска h: ");
				scan_res = scanf("%lf %lf %lf", &start_x, &end_x, &step_h);
				if (scan_res != 3 || start_x >= end_x || step_h <= 0.0) {
					puts("Ошибка: неверные границы или шаг!");
					break;
				}
				printf("Введите искомое значение Y0 и точность eps (например, 2.0 0.01): ");
				scan_res = scanf("%lf %lf", &target_y, &tol_eps);
				if (scan_res != 2 || tol_eps <= 0.0) {
					puts("Ошибка: некорректное значение или точность!");
					break;
				}
				capacity = (int)floor((end_x - start_x) / step_h) + 2;
				px = (double*)malloc((size_t)capacity * sizeof(double));
				py = (double*)malloc((size_t)capacity * sizeof(double));
				if (px == 0 || py == 0) {
					puts("Ошибка: недостаточно памяти!");
					free(px);
					free(py);
					px = 0;
					py = 0;
					break;
				}
				count = find_arg_linear(pactive_fn, start_x, end_x, step_h, target_y, tol_eps, px, py, capacity);
				if (count == 0) {
					puts("Значения функции с заданной точностью на отрезке не найдены.");
				}
				else {
					printf("\nРезультаты линейного поиска (%c(x) ≈ %.4lf):\n", fn_name, target_y);
					for (i = 0; i < count; i++) {
						printf("Найдено: x = %10.4lf  (%c(x) = %12.6lf)\n", px[i], fn_name, py[i]);
					}
				}
				free(px);
				free(py);
				px = 0;
				py = 0;
			}
			else {
				puts("Ошибка: неверный пункт дополнительных опций!");
			}
			break;

		default:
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
 * возвращает результат вычисления Y(x)
 */
double calc_y(double x)
{
	return cos(sin(5.0 * M_PI * x)) / x - cos(M_PI * x);
}

/*
 * Вычисляет значение второй кусочно-заданной функции V(x)
 * x - значение аргумента
 * возвращает результат вычисления V(x)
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
 * Проверяет принадлежность аргумента x области допустимых значений функции
 * pfn - указатель на вычисляемую функцию (calc_y или calc_v)
 * x - проверяемое значение аргумента
 * возвращает 1, если точка входит в ОДЗ, и 0 - в противном случае
 */
int is_in_domain(TFun pfn, double x)
{
	double min_exp_x;               /* граница переполнения exp(-2x) из DBL_MAX */

	if (pfn == calc_y) {
		return fabs(x) >= DOMAIN_EPS;
	}
	min_exp_x = -log(DBL_MAX) / 2.0;
	return x > min_exp_x;
}

/*
 * Определяет тип числового промежутка по символам левой и правой скобок
 * left_br - символ левой скобки ('[' или '(')
 * right_br - символ правой скобки (']' или ')')
 * возвращает код промежутка (1..4) или -1 при ошибке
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
 * Табулирует функцию на заданном промежутке без накопления погрешности шага
 * pfn - указатель на вычисляемую функцию
 * start_x, end_x - границы промежутка; step_h - шаг; bound_mode - тип скобок
 * px, py, pvalid - массивы аргументов, значений и флагов ОДЗ
 * возвращает количество вычисленных точек
 */
int calc_tab_interval(TFun pfn, double start_x, double end_x, double step_h, int bound_mode, double* px, double* py, int* pvalid)
{
	int count = 0;                  /* количество записанных точек */
	int step_idx = 0;               /* целочисленный счетчик шагов */
	double cur_x;                   /* точное значение аргумента на текущем шаге */
	double eps;                     /* допуск машинной точности double */
	int include_left;               /* флаг включения левой границы */
	int include_right;              /* флаг включения правой границы */

	eps = DOMAIN_EPS * (1.0 + fabs(end_x));
	include_left = (bound_mode == 1 || bound_mode == 3);
	include_right = (bound_mode == 1 || bound_mode == 4);

	if (!include_left) {
		step_idx = 1;
	}

	while (1) {
		cur_x = start_x + step_idx * step_h;
		if (include_right) {
			if (cur_x > end_x + eps) {
				break;
			}
		}
		else {
			if (cur_x >= end_x - eps) {
				break;
			}
		}

		px[count] = cur_x;
		if (is_in_domain(pfn, cur_x)) {
			py[count] = pfn(cur_x);
			pvalid[count] = 1;
		}
		else {
			py[count] = 0.0;
			pvalid[count] = 0;
		}
		count++;
		step_idx++;
	}
	return count;
}

/*
 * Заполняет матрицу символов для текстового графика функции
 * x_left, x_right - границы отрезка; pfn - указатель на функцию
 * canvas - двумерный массив символов; pymin, pymax - границы значений Y
 * возвращает 1 при успешном построении и 0, если точек в ОДЗ нет
 */
int fill_plot_canvas(double x_left, double x_right, TFun pfn, char canvas[PLOT_W][PLOT_H], double* pymin, double* pymax)
{
	double vals_y[PLOT_W];          /* значения функции по столбцам */
	int valid_pt[PLOT_W];           /* флаги принадлежности ОДЗ */
	double step_x;                  /* цена деления по оси X */
	double step_y;                  /* цена деления по оси Y */
	double cur_x;                   /* текущий аргумент X */
	double ymin = 0.0;              /* локальный минимум Y */
	double ymax = 0.0;              /* локальный максимум Y */
	int col, row;
	int zero_col, zero_row;
	int has_valid = 0;

	step_x = (x_right - x_left) / (PLOT_W - 1);

	for (col = 0; col < PLOT_W; col++) {
		cur_x = x_left + col * step_x;
		if (is_in_domain(pfn, cur_x)) {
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
		return 0;
	}

	if (fabs(ymax - ymin) < DOMAIN_EPS) {
		ymax += 1.0;
		ymin -= 1.0;
	}

	step_y = (ymax - ymin) / (PLOT_H - 1);
	zero_row = (int)floor(ymax / step_y + 0.5);
	zero_col = (int)floor((0.0 - x_left) / step_x + 0.5);

	for (row = 0; row < PLOT_H; row++) {
		for (col = 0; col < PLOT_W; col++) {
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

	for (col = 0; col < PLOT_W; col++) {
		if (valid_pt[col]) {
			row = (int)floor((ymax - vals_y[col]) / step_y + 0.5);
			if (row >= 0 && row < PLOT_H) {
				canvas[col][row] = '*';
			}
		}
	}

	*pymin = ymin;
	*pymax = ymax;
	return 1;
}

/*
 * Заполняет массивы для 10 точек начиная от x_min с шагом step_dx
 * pfn - указатель на функцию; x_min - начало; step_dx - шаг
 * px, py, pvalid - выходные массивы
 * возвращает количество вычисленных точек (TEN_POINTS)
 */
int fill_ten_steps(TFun pfn, double x_min, double step_dx, double* px, double* py, int* pvalid)
{
	int i;

	for (i = 0; i < TEN_POINTS; i++) {
		px[i] = x_min + i * step_dx;
		if (is_in_domain(pfn, px[i])) {
			py[i] = pfn(px[i]);
			pvalid[i] = 1;
		}
		else {
			py[i] = 0.0;
			pvalid[i] = 0;
		}
	}
	return TEN_POINTS;
}

/*
 * Генерирует count_n случайных точек строго внутри интервала (x_min, x_max)
 * pfn - указатель на функцию; x_min, x_max - границы; count_n - число точек
 * px, py, pvalid - выходные массивы
 * возвращает количество сгенерированных точек
 */
int fill_random_points(TFun pfn, double x_min, double x_max, int count_n, double* px, double* py, int* pvalid)
{
	int i;
	double ratio;

	for (i = 0; i < count_n; i++) {
		ratio = (double)rand() / RAND_MAX;
		if (ratio == 0.0) {
			ratio = RAND_MARGIN;
		}
		if (ratio == 1.0) {
			ratio = 1.0 - RAND_MARGIN;
		}
		px[i] = x_min + ratio * (x_max - x_min);
		if (is_in_domain(pfn, px[i])) {
			py[i] = pfn(px[i]);
			pvalid[i] = 1;
		}
		else {
			py[i] = 0.0;
			pvalid[i] = 0;
		}
	}
	return count_n;
}

/*
 * Считывает вещественные аргументы из текстового файла в массив px
 * pfile_name - имя файла; px - выходной массив; max_count - емкость массива
 * возвращает число прочитанных элементов или -1 при ошибке открытия файла
 */
int read_args_from_file(const char* pfile_name, double* px, int max_count)
{
	int count = 0;
	FILE* pfp;

	pfp = fopen(pfile_name, "r");
	if (pfp == 0) {
		return -1;
	}

	while (count < max_count && fscanf(pfp, "%lf", &px[count]) == 1) {
		count++;
	}

	fclose(pfp);
	return count;
}

/*
 * Записывает таблицу значений функции на отрезке в текстовый файл
 * pfile_name - имя файла; pfn - указатель на функцию
 * start_x, end_x - границы отрезка; step_h - шаг; fn_name - имя функции
 * возвращает количество записанных строк или -1 при ошибке создания файла
 */
int write_table_to_file(const char* pfile_name, TFun pfn, double start_x, double end_x, double step_h, char fn_name)
{
	int count = 0;
	int step_idx = 0;
	double cur_x;
	double eps;
	FILE* pfp;

	pfp = fopen(pfile_name, "w");
	if (pfp == 0) {
		return -1;
	}

	eps = DOMAIN_EPS * (1.0 + fabs(end_x));
	fprintf(pfp, "        x        |       %c(x)\n", fn_name);
	fprintf(pfp, "--------------------------------------\n");

	while (1) {
		cur_x = start_x + step_idx * step_h;
		if (cur_x > end_x + eps) {
			break;
		}
		if (!is_in_domain(pfn, cur_x)) {
			fprintf(pfp, " %15.4lf |     вне ОДЗ\n", cur_x);
		}
		else {
			fprintf(pfp, " %15.4lf | %15.6lf\n", cur_x, pfn(cur_x));
		}
		count++;
		step_idx++;
	}

	fclose(pfp);
	return count;
}

/*
 * Находит максимальное значение функции на отрезке с заданным шагом
 * pfn - указатель на функцию; start_x, end_x - границы; step_h - шаг
 * pmax_x, pmax_y - указатели для записи координаты и значения максимума
 * возвращает 1 при успешном поиске и 0, если на отрезке нет точек в ОДЗ
 */
int find_max_interval(TFun pfn, double start_x, double end_x, double step_h, double* pmax_x, double* pmax_y)
{
	int step_idx = 0;
	int has_valid = 0;
	double cur_x;
	double cur_y;
	double eps;

	eps = DOMAIN_EPS * (1.0 + fabs(end_x));

	while (1) {
		cur_x = start_x + step_idx * step_h;
		if (cur_x > end_x + eps) {
			break;
		}
		if (is_in_domain(pfn, cur_x)) {
			cur_y = pfn(cur_x);
			if (!has_valid || cur_y > *pmax_y) {
				*pmax_y = cur_y;
				*pmax_x = cur_x;
				has_valid = 1;
			}
		}
		step_idx++;
	}
	return has_valid;
}

/*
 * Выполняет линейный поиск аргументов x, для которых |f(x) - target_y| <= tol_eps
 * pfn - указатель на функцию; start_x, end_x - границы; step_h - шаг
 * target_y - искомое значение; tol_eps - точность; pfound_x, pfound_y - массивы результатов
 * возвращает количество найденных совпадений
 */
int find_arg_linear(TFun pfn, double start_x, double end_x, double step_h, double target_y, double tol_eps, double* pfound_x, double* pfound_y, int max_count)
{
	int step_idx = 0;
	int found_count = 0;
	double cur_x;
	double cur_y;
	double eps;

	eps = DOMAIN_EPS * (1.0 + fabs(end_x));

	while (found_count < max_count) {
		cur_x = start_x + step_idx * step_h;
		if (cur_x > end_x + eps) {
			break;
		}
		if (is_in_domain(pfn, cur_x)) {
			cur_y = pfn(cur_x);
			if (fabs(cur_y - target_y) <= tol_eps) {
				pfound_x[found_count] = cur_x;
				pfound_y[found_count] = cur_y;
				found_count++;
			}
		}
		step_idx++;
	}
	return found_count;
}

/*
 * Удаляет из массива одинаковые подряд идущие элементы, оставляя их по одному
 * parr - указатель на целочисленный массив
 * size - исходное количество элементов в массиве
 * возвращает новый размер массива после сжатия
 */
int delete_repeats(int* parr, int size)
{
	int new_size = 1;
	int i;

	if (size <= 0) {
		return 0;
	}

	for (i = 1; i < size; i++) {
		if (parr[i] != parr[new_size - 1]) {
			parr[new_size] = parr[i];
			new_size++;
		}
	}
	return new_size;
}
