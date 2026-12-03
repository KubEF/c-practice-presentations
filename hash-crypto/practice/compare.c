/* Задача 7: готовая программа -- только запустить.
   Раскладывает 1000 ключей user_0 .. user_999 по 128 корзинам
   и печатает самую длинную цепочку и число пустых корзин.
   Компиляция: gcc -Wall -Wextra -std=c17 compare.c -o compare */
#include <stdio.h>
#include "hashfun.h"

#define KEYS 1000
#define M 128

static void stats(const char *name, uint32_t (*hash)(const char *)) {
    size_t len[M] = {0};
    char key[16];
    for (int i = 0; i < KEYS; i++) {
        snprintf(key, sizeof key, "user_%d", i);
        len[bucket_of(hash(key), M)]++;
    }
    size_t longest = 0;
    size_t empty = 0;
    for (size_t i = 0; i < M; i++) {
        if (len[i] > longest) {
            longest = len[i];
        }
        if (len[i] == 0) {
            empty++;
        }
    }
    printf("%-5s: длиннейшая цепочка %2zu, пустых корзин %2zu\n", name, longest, empty);
}

int main(void) {
    printf("ключей на корзину: %.1f\n", (double)KEYS / M); // ключей на корзину: 7.8
    stats("sum", hash_sum);     // sum  : длиннейшая цепочка 70, пустых корзин 73
    stats("kr", hash_kr);       // kr   : длиннейшая цепочка 18, пустых корзин  0
    stats("fnv1a", hash_fnv1a); // fnv1a: длиннейшая цепочка 12, пустых корзин  0
    return 0;
}
