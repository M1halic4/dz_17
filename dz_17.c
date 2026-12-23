#define _CRT_SECURE_NO_WARNINGS

#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 50000

int dz();
int* full_array(int* ptrarr, int n);
void sort_shell_steps(int* ptrarr, int n, const int* steps, int count);
void reverse(int* arr, int count);
int get_shell(int* steps, int n);
int get_hibbard(int* steps, int n);
int get_sedgewick(int* steps, int n);
int get_pratt(int* steps, int n);
int get_ciura(int* steps, int n);
int get_fib(int* steps, int n);
void run_test(const char* name, const int* base, int* work, int n, int (*get_steps)(int*, int));

int main() {
    setlocale(LC_ALL, "RUS");

    dz();
    
    return 0;
}

int dz() {
    srand((unsigned int)time(NULL));
    int* base = (int*)malloc(N * sizeof(int));
    int* work = (int*)malloc(N * sizeof(int));
    full_array(base, N);

    printf("N = %d\n\n", N);
    run_test("1. Shella (N/2)", base, work, N, get_shell);
    run_test("2. Hibbarda (2^k - 1)", base, work, N, get_hibbard);
    run_test("3. Sedzhvika", base, work, N, get_sedgewick);
    run_test("4. Pratta (2^p * 3^q)", base, work, N, get_pratt);
    run_test("5. Ciura", base, work, N, get_ciura);
    run_test("6. Fibonachchi", base, work, N, get_fib);

    free(base);
    free(work);
    return 0;
}

int* full_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++) {
        ptrarr[i] = rand() % 100000;
    }
    return ptrarr;
}

void sort_shell_steps(int* ptrarr, int n, const int* steps, int count) {
    for (int s = 0; s < count; s++) {
        int h = steps[s];
        for (int i = h; i < n; i++) {
            int temp = ptrarr[i];
            int j = i;
            while (j >= h && ptrarr[j - h] > temp) {
                ptrarr[j] = ptrarr[j - h];
                j -= h;
            }
            ptrarr[j] = temp;
        }
    }
}

void reverse(int* arr, int count) {
    for (int i = 0; i < count / 2; i++) {
        int t = arr[i];
        arr[i] = arr[count - 1 - i];
        arr[count - 1 - i] = t;
    }
}

int get_shell(int* steps, int n) {
    int count = 0;
    for (int h = n / 2; h > 0; h /= 2) steps[count++] = h;
    return count;
}

int get_hibbard(int* steps, int n) {
    int count = 0, k = 1, h = 1;
    while (h < n) {
        steps[count++] = h;
        k++;
        h = (1 << k) - 1;
    }
    reverse(steps, count);
    return count;
}

int get_sedgewick(int* steps, int n) {
    int count = 0, k = 0;
    while (1) {
        int h = (k % 2 == 0)
            ? 9 * (1 << k) - 9 * (1 << (k / 2)) + 1
            : 8 * (1 << k) - 6 * (1 << ((k + 1) / 2)) + 1;
        if (h >= n) break;
        steps[count++] = h;
        k++;
    }
    reverse(steps, count);
    return count;
}

int get_pratt(int* steps, int n) {
    int count = 0;
    for (int p = 1; p < n; p *= 2)
        for (int q = p; q < n; q *= 3)
            steps[count++] = q;

    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (steps[i] < steps[j]) {
                int t = steps[i]; steps[i] = steps[j]; steps[j] = t;
            }
    return count;
}

int get_ciura(int* steps, int n) {
    int ciura[] = { 1750, 701, 301, 132, 57, 23, 10, 4, 1 };
    int count = 0;
    for (int i = 0; i < 9; i++)
        if (ciura[i] < n) steps[count++] = ciura[i];
    return count;
}

int get_fib(int* steps, int n) {
    int count = 0, a = 1, b = 2;
    steps[count++] = 1;
    while (b < n) {
        steps[count++] = b;
        int next = a + b;
        a = b;
        b = next;
    }
    reverse(steps, count);
    return count;
}

void run_test(const char* name, const int* base, int* work, int n, int (*get_steps)(int*, int)) {
    int steps[1000];
    for (int i = 0; i < n; i++) work[i] = base[i];
    int count = get_steps(steps, n);
    clock_t t = clock();
    sort_shell_steps(work, n, steps, count);
    double elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("%-25s | %.6f\n", name, elapsed);
}
