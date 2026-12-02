/* Задача 5: игрушечный RSA целиком -- ключи, шифрование, расшифрование.
   Внимание: числа из лекции, 12-битный ключ; настоящий RSA -- 2048+ бит
   и padding (OAEP), без него шифротекст предсказуем.
   Компиляция: gcc -Wall -Wextra -std=c17 task05.c -o task05 */
#include <stdio.h>
#include <stdint.h>

static uint64_t modpow(uint64_t x, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    x %= m;
    while (e) {
        if (e & 1) {
            r = (uint64_t)((unsigned __int128)r * x % m);
        }
        x = (uint64_t)((unsigned __int128)x * x % m);
        e >>= 1;
    }
    return r;
}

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

int main(void) {
    /* а) ключи из простых p=61, q=53 */
    long p = 61;
    long q = 53;
    long n = p * q;
    long phi = (p - 1) * (q - 1);
    long e = 17;
    long x = 0;
    long y = 0;
    (void)extgcd(e, phi, &x, &y);
    long d = ((x % phi) + phi) % phi;
    printf("n=%ld phi=%ld e=%ld d=%ld\n", n, phi, e, d);
    // n=3233 phi=3120 e=17 d=2753

    /* б) шифруем m=65 открытым ключом, расшифровываем закрытым */
    printf("c = 65^17 mod n = %llu\n",
           (unsigned long long)modpow(65, (uint64_t)e, (uint64_t)n));
    // c = 65^17 mod n = 2790
    printf("m = 2790^2753 mod n = %llu\n",
           (unsigned long long)modpow(2790, (uint64_t)d, (uint64_t)n));
    // m = 2790^2753 mod n = 65

    /* в) корректность m^(ed) = m (mod n) для всех m из 1..100 */
    int ok = 1;
    for (long m = 1; m <= 100; m++) {
        uint64_t c = modpow((uint64_t)m, (uint64_t)e, (uint64_t)n);
        if (modpow(c, (uint64_t)d, (uint64_t)n) != (uint64_t)m) {
            ok = 0;
        }
    }
    printf("m^(ed) = m для 1..100: %s\n", ok ? "OK" : "FAIL");
    // m^(ed) = m для 1..100: OK
    return 0;
}
