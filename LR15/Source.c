#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAXR 50
#define MAXC 50
#define T2 7
#define MONTHS 12
#define EMPLOYEES 18
#define EPS 1e-6

int fill_array(double a[][MAXC], int rows, int cols); //заполнение: сумма индексов
int print_array(double a[][MAXC], int rows, int cols); //печать таблицы
double get_corner(double a[][MAXC], int rows, int cols, int which);// угол
double min_in_row(double a[][MAXC], int cols, int row);// минимум в строке
double max_in_col(double a[][MAXC], int rows, int col); // максимум в столбце
int find_on_diagonal(double a[][MAXC], int rows, int cols, double value); // поиск на диагонали

int fill_random_7(int a[T2][T2]);  
int print_int_7(int a[T2][T2]); 
int transpose_7(int src[T2][T2], int dst[T2][T2]); 

int sum_col_gt(int a[T2][T2], int col, int limit);
int sum_row_le(int a[T2][T2], int row, int limit); 
int count_nonzero_row(int a[T2][T2], int row); 
int count_col_less(int a[T2][T2], int col, int limit);  
double avg_even_col(int a[T2][T2], int col);      
double avg_row_multiple3(int a[T2][T2], int row);   
int sum_negative_row(int a[T2][T2], int row);  

int count_pairs_row(int a[T2][T2]); 
int count_pairs_col(int a[T2][T2]);  
int count_pairs_row_col(int a[T2][T2]);

int max_index_7(int a[T2][T2]); 

double avg_salary_month(double salary[][MONTHS], int rows, int month);

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned)time(NULL));

    int rows, cols;
    double array[MAXR][MAXC];

    printf("введите количество строк и столбцов (1..%d): ", MAXR);
    if (scanf("%d %d", &rows, &cols) != 2 || rows < 1 || cols < 1 ||
        rows > MAXR || cols > MAXC)
    {
        printf("ошибка размеров массива.\n");
        while (getchar() != '\n');
        return 1;
    }

    int cnt = fill_array(array, rows, cols);
    printf("заполнено элементов: %d\n", cnt);
    print_array(array, rows, cols);

    printf("\nэлементы в углах:\n");
    printf("правый верхний:  %.2lf\n", get_corner(array, rows, cols, 1));
    printf("левый нижний:    %.2lf\n", get_corner(array, rows, cols, 2));
    printf("правый нижний:   %.2lf\n", get_corner(array, rows, cols, 3));
    printf("левый верхний:   %.2lf\n", get_corner(array, rows, cols, 4));

    if (rows >= 2)
    {
        printf("втора€ строка (a[1][0]): %.2lf\n", array[1][0]);
    }

    if (cols >= 2)
    {
        printf("предпоследний столбец (a[0][%d]): %.2lf\n", cols - 2, array[0][cols - 2]);
    }

    int row_q, col_q;
    double diag_val;

    printf("\nвведите строку дл€ поиска минимума (0..%d): ", rows - 1);
    scanf("%d", &row_q);
    if (row_q >= 0 && row_q < rows)
    {
        printf("минимум в строке %d: %.2lf\n", row_q, min_in_row(array, cols, row_q));
    }

    printf("введите столбец дл€ поиска максимума (0..%d): ", cols - 1);
    scanf("%d", &col_q);
    if (col_q >= 0 && col_q < cols)
    {
        printf("максимум в столбце %d: %.2lf\n", col_q, max_in_col(array, rows, col_q));
    }

    printf("введите значение дл€ поиска на диагонали: ");
    scanf("%lf", &diag_val);
    int diag_idx = find_on_diagonal(array, rows, cols, diag_val);
    if (diag_idx != -1)
    {
        printf("«начение найдено на диагонали, строка/столбец: %d\n", diag_idx);
    }
    else
    {
        printf("на диагонали такого значени€ нет\n");
    }

    // задание 2

    int m[T2][T2], mt[T2][T2];

    int cnt2 = fill_random_7(m);
    printf("заполнено элементов: %d\n", cnt2);

    printf("\nисходный массив:\n");
    print_int_7(m);

    int cntT = transpose_7(m, mt);
    printf("\nтранспонированный массив (элементов: %d):\n", cntT);
    print_int_7(mt);

    printf("сумма 2-го столбца > 10: %d\n", sum_col_gt(m, 1, 10));
    printf("сумма 3-й строки <= 25: %d\n", sum_row_le(m, 2, 25));
    printf("ненулевых в 1-й строке: %d\n", count_nonzero_row(m, 0));
    printf("во 2-м столбце < -5: %d\n", count_col_less(m, 1, -5));
    printf("среднее чЄтных в 3-м столбце: %.3lf\n", avg_even_col(m, 2));
    printf("среднее кратных 3 в 4-й строке: %.3lf\n", avg_row_multiple3(m, 3));
    printf("сумма отрицательных в 5-й строке: %d\n", sum_negative_row(m, 4));

    printf("\nпары одинаковых соседних элементов:\n");
    printf("в одной строке: %d\n", count_pairs_row(m));
    printf("в одном столбце: %d\n", count_pairs_col(m));
    printf("в строке и столбце: %d\n", count_pairs_row_col(m));

    int max_idx = max_index_7(m);
    printf("координаты максимального элемента (самый нижний при равенстве): строка %d, столбец %d\n",
        max_idx / T2, max_idx % T2);

    // задание 3, вариант 18 

    double salary[EMPLOYEES][MONTHS];

    printf("введите зарплаты %d сотрудников за %d мес€цев:\n", EMPLOYEES, MONTHS);
    for (int i = 0; i < EMPLOYEES; i++)
    {
        printf("сотрудник %d:\n", i + 1);
        for (int j = 0; j < MONTHS; j++)
        {
            printf("мес€ц %2d: ", j + 1);
            scanf("%lf", &salary[i][j]);
        }
    }

    printf("\nсредн€€ зарплата за каждый мес€ц:\n");
    for (int j = 0; j < MONTHS; j++)
    {
        double avg = avg_salary_month(salary, EMPLOYEES, j);
        printf("мес€ц %2d: %.2lf\n", j + 1, avg);
    }

    return 0;
}


int fill_array(double a[][MAXC], int rows, int cols)
{
    int count = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            a[i][j] = (double)(i + j);
            count++;
        }
    }
    return count;
}

int print_array(double a[][MAXC], int rows, int cols)
{
    printf("\n     ");
    for (int j = 0; j < cols; j++)
        printf("%8d", j);
    printf("\n");

    int count = 0;
    for (int i = 0; i < rows; i++)
    {
        printf("r%-3d ", i);
        for (int j = 0; j < cols; j++)
        {
            printf("%8.2lf", a[i][j]);
            count++;
        }
        printf("\n");
    }
    return count;
}

double get_corner(double a[][MAXC], int rows, int cols, int which)
{
    if (which == 1)
    {
        return a[0][cols - 1];  // правый верхний
    }
    if (which == 2)
    {
        return a[rows - 1][0]; // левый нижний
    }

    if (which == 3)
    {
        return a[rows - 1][cols - 1]; // правый нижний
    }

    if (which == 4)
    {
        return a[0][0];// левый верхний
    }

    return 0.0;
}

double min_in_row(double a[][MAXC], int cols, int row)
{
    double mn = a[row][0];
    for (int j = 1; j < cols; j++)
        if (a[row][j] < mn) mn = a[row][j];
    return mn;
}

double max_in_col(double a[][MAXC], int rows, int col)
{
    double mx = a[0][col];
    for (int i = 1; i < rows; i++)
        if (a[i][col] > mx) mx = a[i][col];
    return mx;
}

int find_on_diagonal(double a[][MAXC], int rows, int cols, double value)
{
    int n = (rows < cols) ? rows : cols;
    for (int i = 0; i < n; i++)
    {
        if (fabs(a[i][i] - value) < EPS)
            return i;
    }
    return -1;
}


int fill_random_7(int a[T2][T2])
{
    int count = 0;
    for (int i = 0; i < T2; i++)
    {
        for (int j = 0; j < T2; j++)
        {
            a[i][j] = rand() % 21 - 10;
            count++;
        }
    }
    return count;
}

int print_int_7(int a[T2][T2])
{
    int count = 0;
    for (int i = 0; i < T2; i++)
    {
        for (int j = 0; j < T2; j++)
        {
            printf("%5d", a[i][j]);
            count++;
        }

        printf("\n");
    }
    return count;
}

int transpose_7(int src[T2][T2], int dst[T2][T2])
{
    int count = 0;
    for (int i = 0; i < T2; i++)
    {
        for (int j = 0; j < T2; j++)
        {
            dst[j][i] = src[i][j];
            count++;
        }
    }
    return count;
}

int sum_col_gt(int a[T2][T2], int col, int limit)
{
    int s = 0;
    for (int i = 0; i < T2; i++)
        if (a[i][col] > limit) s += a[i][col];
    return s;
}

int sum_row_le(int a[T2][T2], int row, int limit)
{
    int s = 0;
    for (int j = 0; j < T2; j++)
        if (a[row][j] <= limit) s += a[row][j];
    return s;
}

int count_nonzero_row(int a[T2][T2], int row)
{
    int c = 0;
    for (int j = 0; j < T2; j++)
        if (a[row][j] != 0) c++;
    return c;
}

int count_col_less(int a[T2][T2], int col, int limit)
{
    int c = 0;
    for (int i = 0; i < T2; i++)
        if (a[i][col] < limit) c++;
    return c;
}

double avg_even_col(int a[T2][T2], int col)
{
    int sum = 0, cnt = 0;
    for (int i = 0; i < T2; i++)
    {
        if (a[i][col] % 2 == 0)
        {
            sum += a[i][col];
            cnt++;
        }
    }
    return (cnt > 0) ? (double)sum / cnt : 0.0;
}

double avg_row_multiple3(int a[T2][T2], int row)
{
    int sum = 0, cnt = 0;
    for (int j = 0; j < T2; j++)
    {
        if (a[row][j] % 3 == 0)
        {
            sum += a[row][j];
            cnt++;
        }
    }
    return (cnt > 0) ? (double)sum / cnt : 0.0;
}

int sum_negative_row(int a[T2][T2], int row)
{
    int s = 0;
    for (int j = 0; j < T2; j++)
        if (a[row][j] < 0) s += a[row][j];
    return s;
}

int count_pairs_row(int a[T2][T2])
{
    int c = 0;
    for (int i = 0; i < T2; i++)
        for (int j = 0; j < T2 - 1; j++)
            if (a[i][j] == a[i][j + 1]) c++;
    return c;
}

int count_pairs_col(int a[T2][T2])
{
    int c = 0;
    for (int j = 0; j < T2; j++)
        for (int i = 0; i < T2 - 1; i++)
            if (a[i][j] == a[i + 1][j]) c++;
    return c;
}

int count_pairs_row_col(int a[T2][T2])
{
    return count_pairs_row(a) + count_pairs_col(a);
}

int max_index_7(int a[T2][T2])
{
    int maxv = a[0][0];
    int br = 0, bc = 0;
    for (int i = 0; i < T2; i++)
    {
        for (int j = 0; j < T2; j++)
        {
            if (a[i][j] > maxv || (a[i][j] == maxv && i > br))
            {
                maxv = a[i][j];
                br = i;
                bc = j;
            }
        }
    }
    return br * T2 + bc;
}

double avg_salary_month(double salary[][MONTHS], int rows, int month)
{
    double sum = 0.0;
    for (int i = 0; i < rows; i++)
    {
        sum += salary[i][month];
    }
    return sum / rows;
}