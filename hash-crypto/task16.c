/* Задача 6: настоящие RSA-ключи через libgmp.
   Простые ~512 бит, e = 65537, d = e^{-1} mod phi, modpow = mpz_powm.
   ГПСЧ засажен фиксированным seed -- ключи воспроизводимы (только для демо;
   настоящий keygen -- из CSPRNG).
   Компиляция: gcc -Wall -Wextra -std=c17 task06.c -lgmp -o task06 */
#include <stdio.h>
#include <gmp.h>

int main(void) {
    gmp_randstate_t st;
    gmp_randinit_default(st);
    gmp_randseed_ui(st, 42);

    mpz_t p, q, n, phi, g, e, d, m, c, m2;
    mpz_inits(p, q, n, phi, g, e, d, m, c, m2, NULL);

    mpz_urandomb(p, st, 512);
    mpz_nextprime(p, p);
    do {
        mpz_urandomb(q, st, 512);
        mpz_nextprime(q, q);
    } while (mpz_cmp(p, q) == 0);
    mpz_mul(n, p, q);

    mpz_sub_ui(phi, p, 1);
    mpz_sub_ui(g, q, 1);
    mpz_mul(phi, phi, g);

    mpz_set_ui(e, 65537);
    /* теоретический шанс 65537 | phi мал, но проверяем: gcd обязателен */
    while (mpz_divisible_p(phi, e)) {
        mpz_urandomb(p, st, 512);
        mpz_nextprime(p, p);
        do {
            mpz_urandomb(q, st, 512);
            mpz_nextprime(q, q);
        } while (mpz_cmp(p, q) == 0);
        mpz_mul(n, p, q);
        mpz_sub_ui(phi, p, 1);
        mpz_sub_ui(g, q, 1);
        mpz_mul(phi, phi, g);
    }
    mpz_gcdext(g, d, NULL, e, phi);   /* e*d + phi*t = gcd = 1 */
    mpz_mod(d, d, phi);

    printf("n: %zu бит, e: %zu бит\n",
           mpz_sizeinbase(n, 2), mpz_sizeinbase(e, 2));
    // n: 1021 бит, e: 17 бит
    gmp_printf("d = %Zd\n", d);
    // d: число из ~309 цифр (seed зафиксирован, ключи воспроизводимы)

    /* шифруем и расшифровываем сеансовое число */
    mpz_set_ui(m, 123456789);
    mpz_powm(c, m, e, n);
    mpz_powm(m2, c, d, n);
    gmp_printf("m=%Zd -> c=%Zd -> m=%Zd, %s\n",
               m, c, m2, mpz_cmp(m, m2) == 0 ? "OK" : "FAIL");
    // m=123456789 -> c=... -> m=123456789, OK

    mpz_clears(p, q, n, phi, g, e, d, m, c, m2, NULL);
    gmp_randclear(st);
    return 0;
}
