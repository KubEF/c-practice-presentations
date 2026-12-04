/* Задача 13: готовая программа -- RSA из задачи 11 на настоящих числах.
   Библиотека GMP: числа mpz_t любой длины.
   Seed зафиксирован, чтобы вывод совпадал со слайдом; настоящие ключи
   берут простые числа из криптостойкого генератора.
   Компиляция: gcc -Wall -Wextra -std=c17 rsa_gmp.c -lgmp -o rsa_gmp */
#include <stdio.h>
#include <gmp.h>

int main(void) {
    gmp_randstate_t rnd;
    gmp_randinit_default(rnd);
    gmp_randseed_ui(rnd, 42);

    mpz_t p, q, n, phi, e, d, m, c, m2;
    mpz_inits(p, q, n, phi, e, d, m, c, m2, NULL);

    /* простые числа по 512 бит: случайное число и следующее за ним простое */
    mpz_urandomb(p, rnd, 512);
    mpz_nextprime(p, p);
    mpz_urandomb(q, rnd, 512);
    mpz_nextprime(q, q);

    /* те же формулы, что в rsa_keys */
    mpz_mul(n, p, q);                 // n = p * q
    mpz_sub_ui(p, p, 1);
    mpz_sub_ui(q, q, 1);
    mpz_mul(phi, p, q);               // phi = (p - 1) * (q - 1)
    mpz_set_ui(e, 65537);
    if (mpz_invert(d, e, phi) == 0) { // d = e^-1 mod phi
        printf("у e нет обратного по модулю phi -- нужны другие p и q\n");
        return 1;
    }
    printf("n: %zu бит\n", mpz_sizeinbase(n, 2));        // n: 1021 бит
    printf("d: %zu цифр\n", mpz_sizeinbase(d, 10));      // d: 308 цифр

    /* те же формулы, что в rsa_encrypt и rsa_decrypt */
    mpz_set_ui(m, 123456789);
    mpz_powm(c, m, e, n);             // c = m^e mod n
    mpz_powm(m2, c, d, n);            // m = c^d mod n
    printf("c: %zu цифр\n", mpz_sizeinbase(c, 10));      // c: 307 цифр
    gmp_printf("расшифровано: %Zd\n", m2);               // расшифровано: 123456789

    mpz_clears(p, q, n, phi, e, d, m, c, m2, NULL);
    gmp_randclear(rnd);
    return 0;
}
