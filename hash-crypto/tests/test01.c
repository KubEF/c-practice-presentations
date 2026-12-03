// Задача 1: hash_sum, hash_kr, hash_fnv1a
#include "hashfun.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    // пустая строка: хеш равен стартовому значению
    assert(hash_sum("") == 0);
    assert(hash_kr("") == 0);
    assert(hash_fnv1a("") == 2166136261u);
    // один байт: 'a' == 97
    assert(hash_sum("a") == 97);
    assert(hash_kr("a") == 97);
    assert(hash_fnv1a("a") == 3826002220u);
    // точные значения
    assert(hash_sum("cat") == 312);
    assert(hash_kr("cat") == 98262);
    assert(hash_fnv1a("cat") == 108289031u);
    // переполнение uint32_t -- это нормально
    assert(hash_kr("listen") == 3192458695u);
    assert(hash_fnv1a("listen") == 993752742u);
    // сумма не различает анаграммы, остальные различают
    assert(hash_sum("listen") == hash_sum("silent"));
    assert(hash_kr("listen") != hash_kr("silent"));
    assert(hash_fnv1a("listen") != hash_fnv1a("silent"));
    // байт берётся как unsigned char: 'я' в UTF-8 -- 0xD1 0x8F
    assert(hash_sum("я") == 0xD1 + 0x8F);
    puts("test01: ok");
    return 0;
}
