// Задача 11: RSA целиком на числах из лекции
#include "crypto.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    RsaKey k = rsa_keys(61, 53, 17);
    assert(k.n == 3233);
    assert(k.e == 17);
    assert(k.d == 2753);
    assert(rsa_encrypt(k, 65) == 2790);
    assert(rsa_decrypt(k, 2790) == 65);
    for (uint64_t m = 1; m <= 100; m++) { // любое m < n возвращается
        assert(rsa_decrypt(k, rsa_encrypt(k, m)) == m);
    }
    printf("test11: ok, n=%llu e=%llu d=%llu\n",
           (unsigned long long)k.n, (unsigned long long)k.e, (unsigned long long)k.d);
    return 0;
}
