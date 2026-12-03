// Задача 9: modpow
#include "crypto.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    assert(modpow(2, 10, 1000) == 24);   // 1024 mod 1000
    assert(modpow(3, 4, 5) == 1);        // 81 mod 5
    assert(modpow(7, 0, 13) == 1);       // x^0 == 1
    assert(modpow(5, 3, 1) == 0);        // по модулю 1 всё -- 0
    assert(modpow(1000, 2, 7) == 1);     // x больше m: 1000 mod 7 = 6, 36 mod 7 = 1
    assert(modpow(65, 17, 3233) == 2790);  // из лекции: шифрование
    assert(modpow(2790, 2753, 3233) == 65); // и расшифрование
    puts("test09: ok");
    return 0;
}
