/* Задача 9: сравнение djb2 и FNV-1a на последовательных ключах.
   Компиляция: gcc -Wall -Wextra -std=c17 task09.c -o task09 */
#include <stdio.h>
#include <stdlib.h>
#include "hashfun.h"

#define M 1024 /* число корзин, степень двойки */

/* печатает max-корзину и число пустых на ключах user_0 .. user_999 */
static void stats(const char *name, uint32_t (*f)(const char *)) {
    size_t count[M] = {0};
    char key[16];
    for (int i = 0; i < 1000; i++) {
        snprintf(key, sizeof key, "user_%d", i);
        count[bucket_of(f(key), M)]++;
    }
    size_t max = 0;
    size_t empty = 0;
    for (size_t i = 0; i < M; i++) {
        if (count[i] > max) {
            max = count[i];
        }
        if (count[i] == 0) {
            empty++;
        }
    }
    printf("%-5s: max=%zu empty=%zu\n", name, max, empty);
    // djb2 : max=5 empty=606
    // fnv1a: max=5 empty=404
    // равномерный хеш дал бы ~377 пустых
}

int main(void) {
    stats("djb2", hash_djb2);
    stats("fnv1a", hash_fnv1a);
    for (int i = 0; i < 10; i++) {
        char key[16];
        snprintf(key, sizeof key, "user_%d", i);
        printf("user_%d: djb2=%zu fnv1a=%zu\n", i,
               bucket_of(hash_djb2(key), M),
               bucket_of(hash_fnv1a(key), M));
        // user_0: djb2=1011 fnv1a=37      user_5: djb2=1016 fnv1a=70
        // user_1: djb2=1012 fnv1a=658     user_6: djb2=1017 fnv1a=691
        // user_2: djb2=1013 fnv1a=255     user_7: djb2=1018 fnv1a=288
        // user_3: djb2=1014 fnv1a=876     user_8: djb2=1019 fnv1a=189
        // user_4: djb2=1015 fnv1a=473     user_9: djb2=1020 fnv1a=810
    }
    return 0;
}
