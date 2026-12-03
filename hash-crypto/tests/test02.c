// Задача 2: bucket_of
#include "hashfun.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    // пример со слайда: суммы слов по 8 корзинам
    assert(bucket_of(312, 8) == 0); // cat, act
    assert(bucket_of(314, 8) == 2); // dog, god
    assert(bucket_of(338, 8) == 2); // owl
    assert(bucket_of(300, 8) == 4); // bee
    // число корзин -- любое, не только степень двойки
    assert(bucket_of(100, 7) == 2);
    assert(bucket_of(6, 7) == 6);
    assert(bucket_of(7, 7) == 0);
    // одна корзина -- всё в неё
    assert(bucket_of(4294967295u, 1) == 0);
    // номер всегда меньше числа корзин
    for (uint32_t h = 0; h < 1000; h++) {
        assert(bucket_of(h, 10) < 10);
    }
    puts("test02: ok");
    return 0;
}
