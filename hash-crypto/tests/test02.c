// Задача 2: индекс корзины bucket_of
#include "hashfun.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    // маска совпадает с % для степеней двойки
    for (size_t m = 1; m <= 1024; m *= 2) {
        for (uint32_t h = 0; h < 1000u; h++) {
            assert(bucket_of(h, m) == h % m);
        }
    }
    assert(bucket_of(0xFFFFFFFFu, 16) == 15);
    assert(bucket_of(0xABCDEF01u, 256) == 0x01);
    assert(bucket_of(123456789u, 1024) == 123456789u % 1024);
    assert(bucket_of(7u, 1) == 0); // одна корзина принимает всё
    puts("test02: ok");
    return 0;
}
