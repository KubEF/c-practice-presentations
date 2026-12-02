// Задача 9: djb2 против FNV-1a на последовательных ключах
#include "hashfun.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 1024

// max-корзина и число пустых на ключах user_0 .. user_999
static void stats(uint32_t (*f)(const char *), size_t *max, size_t *empty) {
    size_t count[M] = {0};
    char key[16];
    for (int i = 0; i < 1000; i++) {
        snprintf(key, sizeof key, "user_%d", i);
        count[bucket_of(f(key), M)]++;
    }
    *max = 0;
    *empty = 0;
    for (size_t i = 0; i < M; i++) {
        if (count[i] > *max) {
            *max = count[i];
        }
        if (count[i] == 0) {
            (*empty)++;
        }
    }
}

int main(void) {
    size_t max = 0;
    size_t empty = 0;
    stats(hash_djb2, &max, &empty);
    // djb2 кластеризует последовательные ключи: пустых сильно больше
    assert(empty >= 450); // замер: 606
    stats(hash_fnv1a, &max, &empty);
    // FNV-1a близок к равномерному (теория ~377 пустых)
    assert(empty <= 450); // замер: 404
    assert(max <= 5);     // замер: 5
    // первые десять ключей: у djb2 -- 10 соседних корзин
    for (int i = 0; i < 10; i++) {
        char key[16];
        snprintf(key, sizeof key, "user_%d", i);
        assert(bucket_of(hash_djb2(key), M) == (size_t)(1011 + i));
    }
    // у FNV-1a -- разброс (значения из замера лекции)
    assert(bucket_of(hash_fnv1a("user_0"), M) == 37);
    assert(bucket_of(hash_fnv1a("user_4"), M) == 473);
    assert(bucket_of(hash_fnv1a("user_9"), M) == 810);
    puts("test09: ok");
    return 0;
}
