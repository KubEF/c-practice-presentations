// Задача 10: extgcd и inv
#include "crypto.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    int64_t x = 0;
    int64_t y = 0;
    // база рекурсии: НОД(a, 0) = a
    assert(extgcd(5, 0, &x, &y) == 5);
    assert(x == 1 && y == 0);
    // 240 * x + 46 * y == 2
    assert(extgcd(240, 46, &x, &y) == 2);
    assert(240 * x + 46 * y == 2);
    // пример из лекции: 17 * x + 3120 * y == 1
    assert(extgcd(17, 3120, &x, &y) == 1);
    assert(17 * x + 3120 * y == 1);
    // inv
    assert(inv(3, 7) == 5);        // 3 * 5 = 15 = 2*7 + 1
    assert(inv(7, 26) == 15);      // здесь x из extgcd отрицательный
    assert(inv(17, 3120) == 2753); // закрытый ключ из лекции
    assert(inv(6, 9) == 0);        // общий делитель 3 -- обратного нет
    assert(inv(2, 4) == 0);
    for (uint64_t e = 1; e < 11; e++) { // по простому модулю обратный есть у всех
        uint64_t d = inv(e, 11);
        assert(d != 0);
        assert(e * d % 11 == 1);
    }
    puts("test10: ok");
    return 0;
}
