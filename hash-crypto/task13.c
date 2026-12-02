/* Задача 3: быстрое возведение в степень по модулю.
   Square-and-multiply: x^e за O(log e) умножений.
   Компиляция: gcc -Wall -Wextra -std=c17 task03.c -o task03 */
#include <stdio.h>
#include <stdint.h>

/* для демо-размеров mod < 2^32; произведение двух uint64_t -- в __int128 */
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

static uint64_t modpow_count(uint64_t x, uint64_t e, uint64_t m, unsigned *it) {
    uint64_t r = 1;
    x %= m;
    *it = 0;
    while (e) {
        (*it)++;
        if (e & 1) {
            r = (uint64_t)((unsigned __int128)r * x % m);
        }
        x = (uint64_t)((unsigned __int128)x * x % m);
        e >>= 1;
    }
    return r;
}

int main(void) {
    /* а) контроль алгоритма */
    printf("2^10 mod 1000 = %llu (ожидалось 24)\n",
           (unsigned long long)modpow(2, 10, 1000));
    // 2^10 mod 1000 = 24 (ожидалось 24)

    /* б) числовой прогон RSA из лекции */
    printf("65^17 mod 3233 = %llu (ожидалось 2790)\n",
           (unsigned long long)modpow(65, 17, 3233));
    printf("2790^2753 mod 3233 = %llu (ожидалось 65)\n",
           (unsigned long long)modpow(2790, 2753, 3233));

    /* в) цена: итераций ~ log2(e) */
    unsigned it = 0;
    (void)modpow_count(65, 17, 3233, &it);
    printf("итераций для e=17: %u\n", it);       // 5
    (void)modpow_count(65, 2753, 3233, &it);
    printf("итераций для d=2753: %u\n", it);     // 12

    /* г) простое Мерсенна 2^61-1 */
    printf("2^61 mod (2^61-1) = %llu\n",
           (unsigned long long)modpow(2, 61, 2305843009213693951u));
    // 2^61 mod (2^61-1) = 1
    return 0;
}
