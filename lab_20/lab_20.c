#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <locale.h>
#include <windows.h>

void task1() {
    char fname[20] = "temp.txt";
    FILE* in;
    double a, sum;
    int n;

    sum = 0;
    n = 0;

    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла");
        return;
    }

    while (!feof(in)) {
        if (fscanf(in, "%lf", &a) == 1) {
            sum += (int)a;
            n++;
        }
        else
            fgetc(in);
    }

    fclose(in);

    if (n > 0)
        printf("Среднее арифметическое целых чисел из %s = %.2lf\n", fname, sum / n);
    else
        printf("В файле нет чисел\n");
}

void task2() {
    char fname[40], outname[40];
    FILE* in, * out;
    double v;
    int i;

    printf("Укажите файл для чтения\n");
    scanf("%39s", fname);

    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла");
        return;
    }

    for (i = 0; fname[i] != '\0' && fname[i] != '.'; i++)
        outname[i] = fname[i];
    outname[i] = '\0';
    strcat(outname, "raty4");
    strcat(outname, fname + i);

    if ((out = fopen(outname, "wt")) == NULL) {
        printf("Ошибка открытия файла");
        fclose(in);
        return;
    }

    while (!feof(in)) {
        if (fscanf(in, "%lf", &v) == 1)
            fprintf(out, "%d\n", (int)floor(v * 0.3 + 0.5));
        else
            fgetc(in);
    }

    fclose(in);
    fclose(out);
    printf("Результат записан в %s\n", outname);
}

void task3() {
    char fname[40], outname[40];
    FILE* in, * out;
    int pos, c, ch;

    printf("Укажите файл для чтения\n");
    scanf("%39s", fname);

    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла");
        return;
    }

    do {
        printf("Введите позицию ");
        if (scanf("%d", &pos) != 1 || pos < 0) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            break;
        }
        fseek(in, pos, SEEK_SET);
        while ((c = fgetc(in)) != '\n' && c != EOF)
            putchar(c);
        printf("\n");
    } while (1);

    fclose(in);

    printf("Введите имя файла для результата\n");
    scanf("%39s", outname);

    if ((in = fopen(fname, "rt")) == NULL) {
        printf("Ошибка открытия файла");
        return;
    }
    if ((out = fopen(outname, "wt")) == NULL) {
        printf("Ошибка открытия файла");
        fclose(in);
        return;
    }

    while ((c = fgetc(in)) != EOF) {
        if (isdigit(c))
            c = ' ';
        fputc(c, out);
    }

    fclose(in);
    fclose(out);
    printf("Результат записан в %s\n", outname);
}

int main() {
    setlocale(LC_ALL, "rus");

    task1();
    printf("\n");

    task2();
    printf("\n");

    task3();

    return 0;
}
