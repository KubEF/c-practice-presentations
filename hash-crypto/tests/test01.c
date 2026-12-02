// Задача 1: хеш-функции hash_sum, hash_kr, hash_djb2, hash_fnv1a
#include "hashfun.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    // замер из лекции: анаграммы
    assert(hash_sum("listen") == 655);
    assert(hash_sum("silent") == hash_sum("listen"));
    assert(hash_sum("enlist") == hash_sum("listen"));
    // позиционные хеши анаграммы различают
    assert(hash_kr("listen") != hash_kr("silent"));
    assert(hash_djb2("listen") != hash_djb2("silent"));
    assert(hash_fnv1a("listen") != hash_fnv1a("silent"));
    // конкретные значения из замера лекции
    assert(hash_kr("listen") == 3192458695u);
    assert(hash_djb2("listen") == 192495636u);
    assert(hash_fnv1a("listen") == 993752742u);
    assert(hash_djb2("cat") == hash_djb2("cat")); // детерминированность
    assert(hash_fnv1a("") == 2166136261u);        // пустая строка: старт
    assert(hash_sum("") == 0);
    puts("test01: ok");
    return 0;
}
