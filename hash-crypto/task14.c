/* Задача 4: обратный элемент по модулю (расширенный алгоритм Евклида).
   d = e^{-1} mod phi: e*d + phi*t = gcd(e, phi); при gcd = 1 -- d есть.
   Компиляция: gcc -Wall -Wextra -std=c17 task04.c -o task04 */
#include <stdio.h>

static long extgcd(long a, long b, long *x, long *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    long x1 = 0;
    long y1 = 0;
    long g = extgcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

/* возвращает e^{-1} mod m или 0, если обратного нет */
static long inv(long e, long m) {
    long x = 0;
    long y = 0;
    if (extgcd(e, m, &x, &y) != 1) {
        return 0;
    }
    return ((x % m) + m) % m;
}

int main(void) {
    printf("17^-1 mod 3120 = %ld (ожидалось 2753)\n", inv(17, 3120));
    // 17^-1 mod 3120 = 2753 (ожидалось 2753)
    printf("7^-1 mod 26 = %ld (ожидалось 15)\n", inv(7, 26));
    printf("6^-1 mod 3 = %ld (gcd != 1 -- обратного нет)\n", inv(6, 3));

    /* проверка: e * d == 1 (mod phi) */
    printf("17 * 2753 mod 3120 = %ld\n", (long)(17L * 2753L % 3120L));
    // 17 * 2753 mod 3120 = 1
    return 0;
}
