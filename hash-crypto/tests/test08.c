// Задача 8: xor_bytes
#include "crypto.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *msg = "attack at dawn";
    size_t n = strlen(msg);
    unsigned char enc[32];
    unsigned char dec[32];
    xor_bytes(0x42, (const unsigned char *)msg, enc, n);
    assert(enc[0] == 0x23); // 'a' == 0x61, 0x61 ^ 0x42 == 0x23
    assert(enc[6] == 0x62); // пробел 0x20 ^ 0x42
    assert(memcmp(enc, msg, n) != 0);
    // та же функция с тем же ключом расшифровывает
    xor_bytes(0x42, enc, dec, n);
    assert(memcmp(dec, msg, n) == 0);
    // ключ 0 ничего не меняет
    xor_bytes(0, (const unsigned char *)msg, dec, n);
    assert(memcmp(dec, msg, n) == 0);
    printf("test08: ok, шифротекст:");
    for (size_t i = 0; i < n; i++) {
        printf(" %02x", enc[i]);
    }
    printf("\n");
    return 0;
}
